#!/usr/bin/env bash
# ==============================================================================
# fin-4 后端采集守护进程 (netmond.sh)
# 功能：
#   - 自动识别主出口网卡（或通过 --iface 指定）
#   - 每 1s 读取 /sys/class/net/<iface>/statistics/{rx,tx}_bytes 计算实时速率与当日累计
#   - 每 1s 原子写入内存快照 (/dev/shm/.../live.env) 供前端实时查询
#   - 每 30s、跨自然日 (00:00) 及收到退出信号时原子落盘持久化到 data/daily.csv
#   - 以后端启动时刻为 0 增量起点；若 daily.csv 已有当日存档则继续累加
# 用法：
#   ./netmond.sh start [--iface <网卡名>]
#   ./netmond.sh stop
#   ./netmond.sh status
#   ./netmond.sh run [--iface <网卡名>]   # 前台运行采集循环（供 start 调用或调试）
# ==============================================================================

set -u

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
DATA_DIR="${NETMON_DATA_DIR:-${SCRIPT_DIR}/data}"
DAILY_CSV="${DATA_DIR}/daily.csv"

if [[ -d /dev/shm && -w /dev/shm ]]; then
    RUN_DIR="${NETMON_RUN_DIR:-/dev/shm/netmon_$(id -u)}"
else
    RUN_DIR="${NETMON_RUN_DIR:-/tmp/netmon_$(id -u)}"
fi

PID_FILE="${RUN_DIR}/daemon.pid"
LOCK_FILE="${RUN_DIR}/daemon.lock"
LIVE_FILE="${RUN_DIR}/live.env"
LOG_FILE="${RUN_DIR}/daemon.log"

SAMPLE_INTERVAL=1
FLUSH_INTERVAL="${NETMON_FLUSH_INTERVAL:-30}"

STOP_REQUESTED=0
SLEEP_PID=""

usage() {
    cat <<'EOF'
用法: ./netmond.sh <start|stop|status|run> [--iface <网卡名>]

命令:
  start    在后台启动采集守护进程（若已运行则复用）
  stop     优雅停止后台采集进程（停止前强制落盘）
  status   查看守护进程运行状态与当前采集概览
  run      在前台执行采集循环（内部调用或调试使用）

选项:
  --iface <网卡名>  手动指定监测网卡（默认自动检测主出口网卡）
  -h, --help        显示帮助信息
EOF
}

ensure_dirs() {
    mkdir -p "$DATA_DIR" "$RUN_DIR"
    chmod 700 "$RUN_DIR" 2>/dev/null || true
}

# 自动识别主出口网卡
detect_primary_iface() {
    local iface=""

    if command -v ip >/dev/null 2>&1; then
        iface="$(ip route show default 2>/dev/null | awk '/^default/ {for (i = 1; i <= NF; i++) if ($i == "dev") {print $(i + 1); exit}}')"
    fi

    if [[ -z "$iface" && -r /proc/net/route ]]; then
        iface="$(awk 'NR > 1 && $2 == "00000000" {print $1; exit}' /proc/net/route)"
    fi

    if [[ -z "$iface" ]]; then
        local path name state
        for path in /sys/class/net/*; do
            name="${path##*/}"
            [[ "$name" == "lo" ]] && continue
            state=""
            [[ -r "${path}/operstate" ]] && read -r state < "${path}/operstate"
            if [[ "$state" == "up" ]]; then
                iface="$name"
                break
            fi
        done
    fi

    if [[ -z "$iface" ]]; then
        local path name
        for path in /sys/class/net/*; do
            name="${path##*/}"
            [[ "$name" == "lo" ]] && continue
            iface="$name"
            break
        done
    fi

    printf '%s' "$iface"
}

validate_iface() {
    local iface="$1"
    if [[ -z "$iface" ]]; then
        echo "错误: 未检测到可用的主出口网卡。" >&2
        return 1
    fi
    if [[ ! -r "/sys/class/net/${iface}/statistics/rx_bytes" || ! -r "/sys/class/net/${iface}/statistics/tx_bytes" ]]; then
        echo "错误: 网卡 '${iface}' 不存在或无法读取 /sys/class/net/${iface}/statistics/{rx,tx}_bytes。" >&2
        return 1
    fi
    return 0
}

# 判断进程是否存活（排除僵尸进程 Z）
is_pid_alive() {
    local pid="$1"
    [[ "$pid" =~ ^[0-9]+$ ]] || return 1
    kill -0 "$pid" 2>/dev/null || return 1
    if [[ -r "/proc/${pid}/status" ]]; then
        if grep -q '^State:[[:space:]]*Z' "/proc/${pid}/status" 2>/dev/null; then
            return 1
        fi
    fi
    return 0
}

# 判断守护进程是否在运行；若在运行则输出其 PID
get_running_pid() {
    local pid=""
    [[ -r "$PID_FILE" ]] || return 1
    read -r pid < "$PID_FILE" || return 1
    is_pid_alive "$pid" || return 1
    if [[ -r "/proc/${pid}/cmdline" ]]; then
        if ! tr '\0' ' ' < "/proc/${pid}/cmdline" 2>/dev/null | grep -q "netmond\.sh"; then
            return 1
        fi
    fi
    printf '%s' "$pid"
    return 0
}

# 获取高精度时间戳（秒.微秒）
now_epoch_real() {
    if [[ -n "${EPOCHREALTIME:-}" ]]; then
        printf '%s' "$EPOCHREALTIME"
    else
        date '+%s.%N'
    fi
}

# 从 daily.csv 读取指定日期与网卡的历史累计值（无记录则输出 "0 0"）
load_today_from_csv() {
    local target_date="$1"
    local target_iface="$2"

    if [[ ! -r "$DAILY_CSV" ]]; then
        printf '0 0'
        return 0
    fi

    awk -F',' -v d="$target_date" -v i="$target_iface" '
        NR > 1 && $1 == d && $2 == i {
            rx = $3 + 0
            tx = $4 + 0
            found = 1
        }
        END {
            if (found) printf "%.0f %.0f", rx, tx
            else printf "0 0"
        }
    ' "$DAILY_CSV"
}

# 原子持久化写入 daily.csv（更新或追加指定日期与网卡的累计字节数）
flush_daily_csv() {
    local target_date="$1"
    local target_iface="$2"
    local rx_total="$3"
    local tx_total="$4"
    local tmp_file="${DAILY_CSV}.tmp.$$"

    mkdir -p "$DATA_DIR"

    if [[ -r "$DAILY_CSV" ]]; then
        awk -F',' -v OFS=',' -v d="$target_date" -v i="$target_iface" -v rx="$rx_total" -v tx="$tx_total" '
            NR == 1 {
                print "date,iface,rx_bytes,tx_bytes"
                next
            }
            $1 == "" || $2 == "" { next }
            $1 == d && $2 == i {
                print d, i, rx, tx
                updated = 1
                next
            }
            { print $1, $2, $3, $4 }
            END {
                if (!updated) {
                    print d, i, rx, tx
                }
            }
        ' "$DAILY_CSV" > "$tmp_file"
    else
        {
            echo "date,iface,rx_bytes,tx_bytes"
            echo "${target_date},${target_iface},${rx_total},${tx_total}"
        } > "$tmp_file"
    fi

    mv -f "$tmp_file" "$DAILY_CSV"
}

# 原子写入内存快照 live.env
write_live_snapshot() {
    local iface="$1"
    local operstate="$2"
    local sample_time="$3"
    local sample_epoch="$4"
    local rx_bps="$5"
    local tx_bps="$6"
    local today_date="$7"
    local today_rx="$8"
    local today_tx="$9"
    local started_at="${10}"
    local last_flush_at="${11}"
    local tmp_file="${LIVE_FILE}.tmp.$$"

    cat > "$tmp_file" <<EOF
DAEMON_PID=$$
IFACE=${iface}
OPERSTATE=${operstate}
SAMPLE_TIME=${sample_time}
SAMPLE_EPOCH=${sample_epoch}
RX_BPS=${rx_bps}
TX_BPS=${tx_bps}
TODAY_DATE=${today_date}
TODAY_RX=${today_rx}
TODAY_TX=${today_tx}
STARTED_AT=${started_at}
LAST_FLUSH_AT=${last_flush_at}
FLUSH_INTERVAL=${FLUSH_INTERVAL}
DAILY_CSV=${DAILY_CSV}
EOF
    mv -f "$tmp_file" "$LIVE_FILE"
}

handle_stop_signal() {
    STOP_REQUESTED=1
    if [[ -n "${SLEEP_PID:-}" ]]; then
        kill "$SLEEP_PID" 2>/dev/null || true
    fi
}

# 后端采集主循环
run_collector() {
    local iface="$1"
    ensure_dirs

    if [[ -z "$iface" ]]; then
        iface="$(detect_primary_iface)"
    fi
    validate_iface "$iface" || exit 1

    # 单实例文件锁
    exec 9>"$LOCK_FILE"
    if ! flock -n 9; then
        echo "[netmond] 采集进程已在运行，跳过重复启动。" >&2
        exit 0
    fi

    echo "$$" > "$PID_FILE"

    trap '' HUP
    trap handle_stop_signal TERM INT

    local rx_path="/sys/class/net/${iface}/statistics/rx_bytes"
    local tx_path="/sys/class/net/${iface}/statistics/tx_bytes"
    local state_path="/sys/class/net/${iface}/operstate"

    local current_date started_at sample_time now_sec last_flush_epoch last_flush_at
    printf -v current_date '%(%Y-%m-%d)T' -1
    printf -v started_at '%(%Y-%m-%d %H:%M:%S)T' -1
    printf -v now_sec '%(%s)T' -1
    last_flush_epoch="$now_sec"
    last_flush_at="尚未落盘"

    # 若 daily.csv 已有当天记录则继续累加，否则从 0 开始
    local today_rx=0 today_tx=0
    read -r today_rx today_tx <<< "$(load_today_from_csv "$current_date" "$iface")"
    if [[ -r "$DAILY_CSV" ]]; then
        # 确保 CSV 至少有规范表头
        if [[ ! -s "$DAILY_CSV" ]]; then
            echo "date,iface,rx_bytes,tx_bytes" > "$DAILY_CSV"
        fi
    fi

    # 以启动时刻内核计数为基线（增量从 0 起算）
    local prev_rx=0 prev_tx=0 curr_rx=0 curr_tx=0
    local prev_ts curr_ts operstate="unknown"
    read -r prev_rx < "$rx_path"
    read -r prev_tx < "$tx_path"
    [[ -r "$state_path" ]] && read -r operstate < "$state_path"
    prev_ts="$(now_epoch_real)"

    sample_time="$started_at"
    write_live_snapshot "$iface" "$operstate" "$sample_time" "$now_sec" \
        "0" "0" "$current_date" "$today_rx" "$today_tx" "$started_at" "$last_flush_at"

    echo "[${started_at}] netmond started (pid=$$, iface=${iface}, init_today_rx=${today_rx}, init_today_tx=${today_tx})"

    local now_date delta_rx delta_tx rx_bps tx_bps
    while [[ "$STOP_REQUESTED" -eq 0 ]]; do
        sleep "$SAMPLE_INTERVAL" &
        SLEEP_PID=$!
        wait "$SLEEP_PID" 2>/dev/null || true
        SLEEP_PID=""

        [[ "$STOP_REQUESTED" -ne 0 ]] && break

        if [[ ! -r "$rx_path" || ! -r "$tx_path" ]]; then
            operstate="down"
            printf -v sample_time '%(%Y-%m-%d %H:%M:%S)T' -1
            printf -v now_sec '%(%s)T' -1
            write_live_snapshot "$iface" "$operstate" "$sample_time" "$now_sec" \
                "0" "0" "$current_date" "$today_rx" "$today_tx" "$started_at" "$last_flush_at"
            continue
        fi

        read -r curr_rx < "$rx_path"
        read -r curr_tx < "$tx_path"
        curr_ts="$(now_epoch_real)"
        operstate="unknown"
        [[ -r "$state_path" ]] && read -r operstate < "$state_path"

        printf -v now_date '%(%Y-%m-%d)T' -1
        printf -v sample_time '%(%Y-%m-%d %H:%M:%S)T' -1
        printf -v now_sec '%(%s)T' -1

        # 计算增量（兼容网卡重置或计数器回绕）
        if (( curr_rx >= prev_rx )); then
            delta_rx=$(( curr_rx - prev_rx ))
        else
            delta_rx=$curr_rx
        fi

        if (( curr_tx >= prev_tx )); then
            delta_tx=$(( curr_tx - prev_tx ))
        else
            delta_tx=$curr_tx
        fi

        # 按真实采样间隔计算实时速率（字节/秒）
        read -r rx_bps tx_bps <<< "$(awk -v drx="$delta_rx" -v dtx="$delta_tx" -v t1="$prev_ts" -v t2="$curr_ts" '
            BEGIN {
                dt = t2 - t1
                if (dt < 0.05) dt = 1.0
                printf "%.2f %.2f", drx / dt, dtx / dt
            }
        ')"

        prev_rx="$curr_rx"
        prev_tx="$curr_tx"
        prev_ts="$curr_ts"

        # 跨自然日切换：先将前一天最终流量落盘，再归零新一天并立即建档
        if [[ "$now_date" != "$current_date" ]]; then
            flush_daily_csv "$current_date" "$iface" "$today_rx" "$today_tx"
            current_date="$now_date"
            today_rx="$delta_rx"
            today_tx="$delta_tx"
            flush_daily_csv "$current_date" "$iface" "$today_rx" "$today_tx"
            last_flush_epoch="$now_sec"
            last_flush_at="$sample_time"
            echo "[${sample_time}] day rolled over to ${current_date}, flushed archive."
        else
            today_rx=$(( today_rx + delta_rx ))
            today_tx=$(( today_tx + delta_tx ))

            # 每 FLUSH_INTERVAL 秒（默认 30s）落盘一次
            if (( now_sec - last_flush_epoch >= FLUSH_INTERVAL )); then
                flush_daily_csv "$current_date" "$iface" "$today_rx" "$today_tx"
                last_flush_epoch="$now_sec"
                last_flush_at="$sample_time"
            fi
        fi

        write_live_snapshot "$iface" "$operstate" "$sample_time" "$now_sec" \
            "$rx_bps" "$tx_bps" "$current_date" "$today_rx" "$today_tx" "$started_at" "$last_flush_at"
    done

    # 退出前强制落盘最后一段内存累计值
    printf -v sample_time '%(%Y-%m-%d %H:%M:%S)T' -1
    flush_daily_csv "$current_date" "$iface" "$today_rx" "$today_tx"
    rm -f "$PID_FILE" "$LIVE_FILE"
    echo "[${sample_time}] netmond stopped gracefully, final daily.csv flushed (rx=${today_rx}, tx=${today_tx})."
}

cmd_start() {
    local iface="$1"
    ensure_dirs

    local pid
    if pid="$(get_running_pid)"; then
        echo "后台采集服务已在运行 (PID: ${pid})。"
        return 0
    fi

    if [[ -z "$iface" ]]; then
        iface="$(detect_primary_iface)"
    fi
    validate_iface "$iface" || return 1

    rm -f "$PID_FILE" "$LIVE_FILE"

    nohup "$0" run --iface "$iface" >>"$LOG_FILE" 2>&1 </dev/null &

    # 等待守护进程就绪并写出首个内存快照（最多 3 秒）
    local i
    for (( i = 0; i < 30; i++ )); do
        if pid="$(get_running_pid)" && [[ -r "$LIVE_FILE" ]]; then
            echo "后台采集服务已启动 (PID: ${pid}, 监测网卡: ${iface})。"
            return 0
        fi
        sleep 0.1
    done

    echo "错误: 后台采集服务启动超时，请检查日志: ${LOG_FILE}" >&2
    return 1
}

cmd_stop() {
    local pid
    if ! pid="$(get_running_pid)"; then
        rm -f "$PID_FILE" "$LIVE_FILE"
        echo "后台采集服务未在运行。"
        return 0
    fi

    kill -TERM "$pid" 2>/dev/null || true

    local i
    for (( i = 0; i < 30; i++ )); do
        if ! is_pid_alive "$pid"; then
            rm -f "$PID_FILE" "$LIVE_FILE"
            echo "后台采集服务已停止 (PID: ${pid})，数据已落盘至 ${DAILY_CSV}。"
            return 0
        fi
        sleep 0.1
    done

    kill -KILL "$pid" 2>/dev/null || true
    rm -f "$PID_FILE" "$LIVE_FILE"
    echo "后台采集服务已强制停止 (PID: ${pid})。"
}

cmd_status() {
    local pid
    if pid="$(get_running_pid)"; then
        echo "状态: 运行中 (PID: ${pid})"
        echo "内存快照: ${LIVE_FILE}"
        echo "持久化文件: ${DAILY_CSV}"
        if [[ -r "$LIVE_FILE" ]]; then
            echo "--- 当前内存快照 ---"
            cat "$LIVE_FILE"
        fi
        return 0
    else
        echo "状态: 未运行"
        echo "持久化文件: ${DAILY_CSV}"
        return 1
    fi
}

main() {
    local action="${1:-}"
    local iface="${NETMON_IFACE:-}"

    if [[ -z "$action" || "$action" == "-h" || "$action" == "--help" ]]; then
        usage
        exit 0
    fi
    shift

    while [[ $# -gt 0 ]]; do
        case "$1" in
            --iface)
                if [[ $# -lt 2 ]]; then
                    echo "错误: --iface 需要指定网卡名称。" >&2
                    exit 1
                fi
                iface="$2"
                shift 2
                ;;
            -h|--help)
                usage
                exit 0
                ;;
            *)
                echo "错误: 未知参数 '$1'" >&2
                usage >&2
                exit 1
                ;;
        esac
    done

    case "$action" in
        start)  cmd_start "$iface" ;;
        stop)   cmd_stop ;;
        status) cmd_status ;;
        run)    run_collector "$iface" ;;
        *)
            echo "错误: 未知命令 '${action}'" >&2
            usage >&2
            exit 1
            ;;
    esac
}

main "$@"
