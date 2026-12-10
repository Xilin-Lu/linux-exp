#!/usr/bin/env bash
# ==============================================================================
# fin-4 前端交互式网络监控菜单 (netmon.sh)
# 架构：前后端分离
#   - 后端 netmond.sh：每 1s 读取内核 sysfs 写内存快照，每 30s 落盘 data/daily.csv
#   - 前端 netmon.sh ：启动时自动确保后端运行，提供实时时钟菜单与 A/B/C/D 功能
# 用法：
#   ./netmon.sh [--iface <网卡名>]
#   ./netmon.sh --daemon <start|stop|status> [--iface <网卡名>]
# ==============================================================================

set -u

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
DAEMON_SCRIPT="${SCRIPT_DIR}/netmond.sh"
DATA_DIR="${NETMON_DATA_DIR:-${SCRIPT_DIR}/data}"
DAILY_CSV="${DATA_DIR}/daily.csv"

if [[ -d /dev/shm && -w /dev/shm ]]; then
    RUN_DIR="${NETMON_RUN_DIR:-/dev/shm/netmon_$(id -u)}"
else
    RUN_DIR="${NETMON_RUN_DIR:-/tmp/netmon_$(id -u)}"
fi

PID_FILE="${RUN_DIR}/daemon.pid"
LIVE_FILE="${RUN_DIR}/live.env"

IS_TTY=0
[[ -t 0 && -t 1 ]] && IS_TTY=1

IFACE_ARG=""
MAIN_STOP=0
SUB_STOP=0

# 内存快照字段
LIVE_DAEMON_PID=""
LIVE_IFACE=""
LIVE_OPERSTATE=""
LIVE_SAMPLE_TIME=""
LIVE_SAMPLE_EPOCH=""
LIVE_RX_BPS="0"
LIVE_TX_BPS="0"
LIVE_TODAY_DATE=""
LIVE_TODAY_RX="0"
LIVE_TODAY_TX="0"
LIVE_STARTED_AT=""
LIVE_LAST_FLUSH_AT=""
LIVE_FLUSH_INTERVAL="30"

usage() {
    cat <<'EOF'
用法:
  ./netmon.sh [--iface <网卡名>]
  ./netmon.sh --daemon <start|stop|status> [--iface <网卡名>]

选项:
  --iface <网卡名>                指定监测网卡（默认自动识别主出口网卡）
  --daemon <start|stop|status>    快捷管理后台采集守护进程 netmond.sh
  -h, --help                      显示帮助信息
EOF
}

cleanup_terminal() {
    if [[ "$IS_TTY" -eq 1 ]]; then
        printf '\033[?25h\033[0m'
    fi
}

handle_main_sigint() {
    MAIN_STOP=1
}

handle_sub_sigint() {
    SUB_STOP=1
}

# 安全读取内存快照 live.env（不直接 source，避免异常输入执行）
read_live_snapshot() {
    [[ -r "$LIVE_FILE" ]] || return 1

    LIVE_DAEMON_PID=""
    LIVE_IFACE=""
    LIVE_OPERSTATE=""
    LIVE_SAMPLE_TIME=""
    LIVE_SAMPLE_EPOCH=""
    LIVE_RX_BPS="0"
    LIVE_TX_BPS="0"
    LIVE_TODAY_DATE=""
    LIVE_TODAY_RX="0"
    LIVE_TODAY_TX="0"
    LIVE_STARTED_AT=""
    LIVE_LAST_FLUSH_AT=""
    LIVE_FLUSH_INTERVAL="30"

    local key val
    while IFS='=' read -r key val; do
        case "$key" in
            DAEMON_PID)     LIVE_DAEMON_PID="$val" ;;
            IFACE)          LIVE_IFACE="$val" ;;
            OPERSTATE)      LIVE_OPERSTATE="$val" ;;
            SAMPLE_TIME)    LIVE_SAMPLE_TIME="$val" ;;
            SAMPLE_EPOCH)   LIVE_SAMPLE_EPOCH="$val" ;;
            RX_BPS)         LIVE_RX_BPS="$val" ;;
            TX_BPS)         LIVE_TX_BPS="$val" ;;
            TODAY_DATE)     LIVE_TODAY_DATE="$val" ;;
            TODAY_RX)       LIVE_TODAY_RX="$val" ;;
            TODAY_TX)       LIVE_TODAY_TX="$val" ;;
            STARTED_AT)     LIVE_STARTED_AT="$val" ;;
            LAST_FLUSH_AT)  LIVE_LAST_FLUSH_AT="$val" ;;
            FLUSH_INTERVAL) LIVE_FLUSH_INTERVAL="$val" ;;
        esac
    done < "$LIVE_FILE"

    [[ -n "$LIVE_IFACE" ]]
}

get_daemon_pid() {
    local pid=""
    [[ -r "$PID_FILE" ]] || return 1
    read -r pid < "$PID_FILE" || return 1
    [[ "$pid" =~ ^[0-9]+$ ]] || return 1
    kill -0 "$pid" 2>/dev/null || return 1
    if [[ -r "/proc/${pid}/status" ]] && grep -q '^State:[[:space:]]*Z' "/proc/${pid}/status" 2>/dev/null; then
        return 1
    fi
    printf '%s' "$pid"
    return 0
}

# 启动前端前自动确保后台采集服务运行
ensure_daemon_running() {
    if [[ ! -x "$DAEMON_SCRIPT" ]]; then
        if [[ -f "$DAEMON_SCRIPT" ]]; then
            chmod +x "$DAEMON_SCRIPT" 2>/dev/null || true
        else
            echo "错误: 未找到后端脚本 ${DAEMON_SCRIPT}" >&2
            return 1
        fi
    fi

    if get_daemon_pid >/dev/null && [[ -r "$LIVE_FILE" ]]; then
        return 0
    fi

    local args=(start)
    [[ -n "$IFACE_ARG" ]] && args+=(--iface "$IFACE_ARG")

    bash "$DAEMON_SCRIPT" "${args[@]}" >/dev/null
}

# 字节数格式化（支持整数与小数）
format_bytes() {
    awk -v b="${1:-0}" '
        BEGIN {
            b += 0
            if (b < 1024) {
                printf "%.0f B", b
            } else if (b < 1048576) {
                printf "%.2f KB", b / 1024
            } else if (b < 1073741824) {
                printf "%.2f MB", b / 1048576
            } else if (b < 1099511627776) {
                printf "%.2f GB", b / 1073741824
            } else {
                printf "%.2f TB", b / 1099511627776
            }
        }
    '
}

# 速率格式化 + Mbps + 对数刻度 ASCII 进度条
format_rate_row() {
    local label="$1"
    local bps="$2"
    local peak_bps="$3"

    awk -v label="$label" -v bps="${bps:-0}" -v peak="${peak_bps:-0}" '
        function fmt_rate(v) {
            if (v < 1024) return sprintf("%7.1f B/s ", v)
            if (v < 1048576) return sprintf("%7.2f KB/s", v / 1024)
            if (v < 1073741824) return sprintf("%7.2f MB/s", v / 1048576)
            return sprintf("%7.2f GB/s", v / 1073741824)
        }
        BEGIN {
            bps += 0
            peak += 0
            mbps = (bps * 8.0) / 1000000.0
            width = 24
            if (bps <= 0) {
                filled = 0
            } else {
                # 对数刻度：约 100 B/s ~ 100 MB/s 映射到 1..24 格
                ratio = (log(bps + 1) / log(10) - 2.0) / 6.0
                if (ratio < 0.05) ratio = 0.05
                if (ratio > 1.0) ratio = 1.0
                filled = int(ratio * width + 0.5)
                if (filled > width) filled = width
            }
            bar = ""
            for (i = 1; i <= width; i++) {
                bar = bar (i <= filled ? "#" : ".")
            }
            printf "%s  %s  (%6.2f Mbps)  [%s]  峰值: %s",
                label, fmt_rate(bps), mbps, bar, fmt_rate(peak)
        }
    '
}

# ------------------------------------------------------------------------------
# A: 实时上传、下载速率显示
# ------------------------------------------------------------------------------
view_realtime_rate() {
    SUB_STOP=0
    trap handle_sub_sigint INT

    local peak_rx="0" peak_tx="0" now_str key
    if [[ "$IS_TTY" -eq 1 ]]; then
        printf '\033[2J\033[H\033[?25l'
    fi

    while [[ "$SUB_STOP" -eq 0 ]]; do
        ensure_daemon_running || true
        printf -v now_str '%(%Y-%m-%d %H:%M:%S)T' -1

        if [[ "$IS_TTY" -eq 1 ]]; then
            printf '\033[H'
        fi

        if read_live_snapshot; then
            read -r peak_rx peak_tx <<< "$(awk -v rx="$LIVE_RX_BPS" -v tx="$LIVE_TX_BPS" -v prx="$peak_rx" -v ptx="$peak_tx" '
                BEGIN {
                    if (rx + 0 > prx + 0) prx = rx + 0
                    if (tx + 0 > ptx + 0) ptx = tx + 0
                    printf "%.2f %.2f", prx, ptx
                }
            ')"

            local tx_line rx_line today_tx_h today_rx_h
            tx_line="$(format_rate_row "上传速率 (TX):" "$LIVE_TX_BPS" "$peak_tx")"
            rx_line="$(format_rate_row "下载速率 (RX):" "$LIVE_RX_BPS" "$peak_rx")"
            today_tx_h="$(format_bytes "$LIVE_TODAY_TX")"
            today_rx_h="$(format_bytes "$LIVE_TODAY_RX")"

            printf '=== [A] 实时上传、下载速率显示 ===\033[K\n'
            printf '当前时间: %s  |  主出口网卡: %s (%s)  |  后端PID: %s\033[K\n' \
                "$now_str" "$LIVE_IFACE" "$LIVE_OPERSTATE" "$LIVE_DAEMON_PID"
            printf '采集周期: 1s (内存快照实时读取)  |  快照时间: %s\033[K\n' "$LIVE_SAMPLE_TIME"
            printf -- '--------------------------------------------------------------------------------\033[K\n'
            printf '%s\033[K\n' "$tx_line"
            printf '%s\033[K\n' "$rx_line"
            printf -- '--------------------------------------------------------------------------------\033[K\n'
            printf '今日实时累计:  上传 %s   |   下载 %s\033[K\n' "$today_tx_h" "$today_rx_h"
            printf '\033[K\n'
            if [[ "$IS_TTY" -eq 1 ]]; then
                printf '按 [q] 或 [Ctrl+C] 返回主菜单...\033[K\n\033[J'
            fi
        else
            printf '=== [A] 实时上传、下载速率显示 ===\033[K\n'
            printf '当前时间: %s\033[K\n' "$now_str"
            printf '提示: 暂未读取到后端内存快照 (%s)，正在重试...\033[K\n' "$LIVE_FILE"
            if [[ "$IS_TTY" -eq 1 ]]; then
                printf '按 [q] 或 [Ctrl+C] 返回主菜单...\033[K\n\033[J'
            fi
        fi

        # 非交互模式下仅输出一帧即可返回
        if [[ "$IS_TTY" -eq 0 ]]; then
            break
        fi

        key=""
        if IFS= read -r -t 1 -n 1 -s key; then
            if [[ "$key" == $'\x1b' ]]; then
                IFS= read -r -t 0.05 -n 4 -s _ || true
                continue
            fi
            case "$key" in
                q|Q) break ;;
            esac
        fi
    done

    trap handle_main_sigint INT
    if [[ "$IS_TTY" -eq 1 ]]; then
        printf '\033[?25h'
    fi
}

# ------------------------------------------------------------------------------
# B: 每日上传、下载流量统计（合并持久化 daily.csv 与内存实时值）
# ------------------------------------------------------------------------------
render_daily_table() {
    local csv_file="$1"
    local live_date="$2"
    local live_iface="$3"
    local live_rx="$4"
    local live_tx="$5"

    awk -F',' \
        -v ld="$live_date" \
        -v li="$live_iface" \
        -v lrx="${live_rx:-0}" \
        -v ltx="${live_tx:-0}" '
        function fmt_b(v) {
            v += 0
            if (v < 1024) return sprintf("%.0f B", v)
            if (v < 1048576) return sprintf("%.2f KB", v / 1024)
            if (v < 1073741824) return sprintf("%.2f MB", v / 1048576)
            if (v < 1099511627776) return sprintf("%.2f GB", v / 1073741824)
            return sprintf("%.2f TB", v / 1099511627776)
        }
        NR > 1 && $1 != "" && $2 != "" {
            k = $1 SUBSEP $2
            if (!(k in seen)) {
                seen[k] = 1
                keys[++n] = k
            }
            rx[k] = $3 + 0
            tx[k] = $4 + 0
        }
        END {
            if (ld != "" && li != "") {
                lk = ld SUBSEP li
                if (!(lk in seen)) {
                    seen[lk] = 1
                    keys[++n] = lk
                }
                rx[lk] = lrx + 0
                tx[lk] = ltx + 0
            }

            if (n == 0) {
                print "(暂无每日流量统计记录)"
                exit 0
            }

            # 简单冒泡按日期升序排序（条目数少，跨 awk 版本兼容性最佳）
            for (i = 1; i <= n; i++) {
                for (j = i + 1; j <= n; j++) {
                    if (keys[i] > keys[j]) {
                        tmp = keys[i]; keys[i] = keys[j]; keys[j] = tmp
                    }
                }
            }

            printf "日期         网卡         上传流量(TX)   下载流量(RX)     当日总流量  状态\n"
            printf "------------------------------------------------------------------------------\n"

            sum_tx = 0
            sum_rx = 0
            for (i = 1; i <= n; i++) {
                k = keys[i]
                split(k, parts, SUBSEP)
                d = parts[1]; iface = parts[2]
                cur_tx = tx[k]
                cur_rx = rx[k]
                cur_tot = cur_tx + cur_rx
                sum_tx += cur_tx
                sum_rx += cur_rx
                tag = (d == ld && iface == li) ? "[实时累计]" : "[已存档]"
                printf "%-12s %-10s %14s %14s %14s  %s\n",
                    d, iface, fmt_b(cur_tx), fmt_b(cur_rx), fmt_b(cur_tot), tag
            }

            if (n > 1) {
                printf "------------------------------------------------------------------------------\n"
                printf "累计合计     %-10s %14s %14s %14s\n",
                    "-", fmt_b(sum_tx), fmt_b(sum_rx), fmt_b(sum_tx + sum_rx)
            }
        }
    ' "$csv_file" 2>/dev/null
}

view_daily_traffic() {
    SUB_STOP=0
    trap handle_sub_sigint INT

    local now_str key
    if [[ "$IS_TTY" -eq 1 ]]; then
        printf '\033[2J\033[H\033[?25l'
    fi

    while [[ "$SUB_STOP" -eq 0 ]]; do
        ensure_daemon_running || true
        printf -v now_str '%(%Y-%m-%d %H:%M:%S)T' -1

        if [[ "$IS_TTY" -eq 1 ]]; then
            printf '\033[H'
        fi

        local csv_input="/dev/null"
        [[ -r "$DAILY_CSV" ]] && csv_input="$DAILY_CSV"

        if read_live_snapshot; then
            printf '=== [B] 每日上传、下载流量统计 ===\033[K\n'
            printf '当前时间: %s  |  监测网卡: %s  |  后端PID: %s\033[K\n' \
                "$now_str" "$LIVE_IFACE" "$LIVE_DAEMON_PID"
            printf '统计起点: 后端启动于 %s (若当日有存档则继续累加)\033[K\n' "$LIVE_STARTED_AT"
            printf '持久化策略: 每 %ss 落盘一次  |  最近落盘: %s\033[K\n' \
                "$LIVE_FLUSH_INTERVAL" "$LIVE_LAST_FLUSH_AT"
            printf '存档路径: %s\033[K\n' "$DAILY_CSV"
            printf '\033[K\n'

            local line
            while IFS= read -r line; do
                printf '%s\033[K\n' "$line"
            done < <(render_daily_table "$csv_input" "$LIVE_TODAY_DATE" "$LIVE_IFACE" "$LIVE_TODAY_RX" "$LIVE_TODAY_TX")

            printf '\033[K\n'
            if [[ "$IS_TTY" -eq 1 ]]; then
                printf '每秒自动刷新，按 [q] / [Enter] 或 [Ctrl+C] 返回主菜单...\033[K\n\033[J'
            fi
        else
            printf '=== [B] 每日上传、下载流量统计 ===\033[K\n'
            printf '当前时间: %s  |  提示: 后端未提供内存快照，仅展示磁盘存档\033[K\n\n' "$now_str"
            render_daily_table "$csv_input" "" "" "0" "0"
            if [[ "$IS_TTY" -eq 1 ]]; then
                printf '\n按 [q] / [Enter] 或 [Ctrl+C] 返回主菜单...\033[K\n\033[J'
            fi
        fi

        if [[ "$IS_TTY" -eq 0 ]]; then
            break
        fi

        key=""
        if IFS= read -r -t 1 -n 1 -s key; then
            if [[ "$key" == $'\x1b' ]]; then
                IFS= read -r -t 0.05 -n 4 -s _ || true
                continue
            fi
            case "$key" in
                q|Q|"") break ;;
            esac
        fi
    done

    trap handle_main_sigint INT
    if [[ "$IS_TTY" -eq 1 ]]; then
        printf '\033[?25h'
    fi
}

# ------------------------------------------------------------------------------
# C: Top5 远程 TCP 端口连接数统计（仅统计 ESTABLISHED）
# ------------------------------------------------------------------------------
collect_remote_tcp_ports() {
    if command -v ss >/dev/null 2>&1; then
        # ss -ntH state established 输出 4 列：Recv-Q Send-Q Local Peer
        ss -ntH state established 2>/dev/null | awk '
            NF >= 4 {
                peer = $NF
                sub(/.*:/, "", peer)
                if (peer ~ /^[0-9]+$/ && (peer + 0) > 0) {
                    print peer
                }
            }
        '
    else
        # 纯内核兜底：解析 /proc/net/tcp 与 /proc/net/tcp6 中状态为 01 (ESTABLISHED) 的远程端口
        awk '
            FNR == 1 { next }
            $4 == "01" {
                split($3, a, ":")
                if (length(a[2]) > 0) {
                    port = strtonum("0x" a[2])
                    if (port > 0) print port
                }
            }
        ' /proc/net/tcp /proc/net/tcp6 2>/dev/null
    fi
}

render_top5_tcp_ports() {
    local services_file="/etc/services"
    [[ -r "$services_file" ]] || services_file="/dev/null"

    local ports_data
    ports_data="$(collect_remote_tcp_ports)"

    if [[ -z "$ports_data" ]]; then
        echo "当前无 ESTABLISHED 状态的远程 TCP 连接。"
        return 0
    fi

    local total_conns
    total_conns="$(printf '%s\n' "$ports_data" | wc -l | tr -d ' ')"

    echo "ESTABLISHED 状态 TCP 连接总数: ${total_conns}"
    echo ""

    printf '%s\n' "$ports_data" | sort | uniq -c | sort -k1,1nr -k2,2n | head -n 5 | \
        awk -v total="$total_conns" -v svc_file="$services_file" '
            BEGIN {
                while ((getline line < svc_file) > 0) {
                    if (line ~ /^#/ || line ~ /^[[:space:]]*$/) continue
                    split(line, f)
                    if (f[2] ~ /\/tcp$/) {
                        p = f[2]
                        sub(/\/tcp$/, "", p)
                        if (!(p in svc)) svc[p] = f[1]
                    }
                }
                close(svc_file)

                printf "排名   远程端口   常见服务           连接数      占比  分布\n"
                printf "----------------------------------------------------------------------\n"
            }
            {
                cnt = $1 + 0
                port = $2
                name = (port in svc) ? svc[port] : "-"
                pct = (total > 0) ? (cnt * 100.0 / total) : 0
                w = int(pct / 5 + 0.5)
                if (cnt > 0 && w < 1) w = 1
                if (w > 20) w = 20
                bar = ""
                for (i = 1; i <= 20; i++) bar = bar (i <= w ? "#" : ".")
                printf "#%-5d %-10s %-14s %10d %8.1f%%  [%s]\n", NR, port, name, cnt, pct, bar
            }
        '
}

view_top5_tcp_ports() {
    SUB_STOP=0
    trap handle_sub_sigint INT

    local now_str key src_label
    if command -v ss >/dev/null 2>&1; then
        src_label="ss -ntH state established"
    else
        src_label="/proc/net/tcp + /proc/net/tcp6"
    fi

    while [[ "$SUB_STOP" -eq 0 ]]; do
        printf -v now_str '%(%Y-%m-%d %H:%M:%S)T' -1
        if [[ "$IS_TTY" -eq 1 ]]; then
            printf '\033[2J\033[H'
        fi

        echo "=== [C] Top5 远程 TCP 端口连接数统计 ==="
        echo "统计时间: ${now_str}  |  过滤状态: ESTABLISHED  |  数据源: ${src_label}"
        echo "----------------------------------------------------------------------"
        render_top5_tcp_ports
        echo ""

        if [[ "$IS_TTY" -eq 0 ]]; then
            break
        fi

        printf '按 [r] 立即刷新，按 [q] / [Enter] 或 [Ctrl+C] 返回主菜单... '
        key=""
        if IFS= read -r -n 1 -s key; then
            if [[ "$key" == $'\x1b' ]]; then
                IFS= read -r -t 0.05 -n 4 -s _ || true
                continue
            fi
            case "$key" in
                r|R) continue ;;
                *)   break ;;
            esac
        else
            break
        fi
    done

    trap handle_main_sigint INT
}

# ------------------------------------------------------------------------------
# 主菜单绘制与实时时钟刷新
# ------------------------------------------------------------------------------
draw_main_menu() {
    local hint="${1:-}"
    local now_str
    printf -v now_str '%(%Y-%m-%d %H:%M:%S)T' -1

    if [[ "$IS_TTY" -eq 1 ]]; then
        printf '\033[2J\033[H'
    fi

    echo "--------------------"
    printf 'Linux      %s\n' "$now_str"
    echo "--------------------"
    echo "A:实时上传、下载速率显示"
    echo "B:每日上传、下载流量统计"
    echo "C:Top5远程TCP端口连接数统计"
    echo "D:退出"
    echo "--------------------"

    if [[ "$IS_TTY" -eq 1 ]]; then
        printf '请输入选项 [A-D]: '
        if [[ -n "$hint" ]]; then
            printf '\033[s\n%s\033[K\033[u' "$hint"
        fi
    fi
}

# 原地刷新第 2 行实时时间（精确到秒）
refresh_menu_clock() {
    local now_str
    printf -v now_str '%(%Y-%m-%d %H:%M:%S)T' -1
    printf '\033[?25l\033[s\033[2;12H%s\033[K\033[u\033[?25h' "$now_str"
}

print_exit_summary() {
    local pid=""
    echo ""
    echo "已退出前端交互菜单。"
    if pid="$(get_daemon_pid)"; then
        echo "后台采集服务 netmond.sh 仍在持续运行 (PID: ${pid})。"
        echo "  查看状态: ./netmond.sh status"
        echo "  停止服务: ./netmond.sh stop"
    fi
}

# 交互式 TTY 主循环（每秒刷新实时时钟 + 单键即时响应）
run_tty_loop() {
    local hint="" key="" choice=""

    while [[ "$MAIN_STOP" -eq 0 ]]; do
        draw_main_menu "$hint"
        hint=""

        while [[ "$MAIN_STOP" -eq 0 ]]; do
            key=""
            if IFS= read -r -t 1 -n 1 -s key; then
                # 丢弃方向键等 ANSI 转义序列，避免误触发 A/B/C/D
                if [[ "$key" == $'\x1b' ]]; then
                    IFS= read -r -t 0.05 -n 4 -s _ || true
                    continue
                fi
                # 忽略纯回车/空白误触
                if [[ -z "$key" || "$key" =~ [[:space:]] ]]; then
                    refresh_menu_clock
                    continue
                fi

                choice="${key^^}"
                case "$choice" in
                    A)
                        view_realtime_rate
                        break
                        ;;
                    B)
                        view_daily_traffic
                        break
                        ;;
                    C)
                        view_top5_tcp_ports
                        break
                        ;;
                    D)
                        MAIN_STOP=1
                        break
                        ;;
                    *)
                        hint="提示: 无效选项 '${key}'，请按 A-D 选择功能。"
                        printf '\033[s\n%s\033[K\033[u' "$hint"
                        ;;
                esac
            else
                local rc=$?
                if [[ "$rc" -gt 128 ]]; then
                    # 1 秒超时：原地刷新第 2 行实时时间
                    refresh_menu_clock
                else
                    # EOF
                    MAIN_STOP=1
                    break
                fi
            fi
        done
    done

    print_exit_summary
}

# 非 TTY 环境降级循环（用于管道/脚本化测试）
run_non_tty_loop() {
    local raw_input choice
    while true; do
        draw_main_menu ""
        printf '请输入选项 [A-D]: '
        if ! IFS= read -r raw_input; then
            echo ""
            echo "检测到输入结束 (EOF)，退出前端菜单。"
            break
        fi

        choice="${raw_input#"${raw_input%%[![:space:]]*}"}"
        choice="${choice%"${choice##*[![:space:]]}"}"
        choice="${choice^^}"

        echo ""
        case "$choice" in
            A) view_realtime_rate ;;
            B) view_daily_traffic ;;
            C) view_top5_tcp_ports ;;
            D)
                print_exit_summary
                break
                ;;
            "")
                echo "提示: 输入不能为空，请输入 A-D 中的字母。"
                ;;
            *)
                echo "提示: 无效选项 '${raw_input}'，请输入 A-D 中的字母。"
                ;;
        esac
        echo ""
    done
}

main() {
    local daemon_action=""

    while [[ $# -gt 0 ]]; do
        case "$1" in
            --iface)
                if [[ $# -lt 2 ]]; then
                    echo "错误: --iface 需要指定网卡名称。" >&2
                    exit 1
                fi
                IFACE_ARG="$2"
                shift 2
                ;;
            --daemon)
                if [[ $# -lt 2 ]]; then
                    echo "错误: --daemon 需要指定 start|stop|status。" >&2
                    exit 1
                fi
                daemon_action="$2"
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

    if [[ -n "$daemon_action" ]]; then
        local d_args=("$daemon_action")
        [[ -n "$IFACE_ARG" ]] && d_args+=(--iface "$IFACE_ARG")
        exec bash "$DAEMON_SCRIPT" "${d_args[@]}"
    fi

    trap cleanup_terminal EXIT
    trap handle_main_sigint INT TERM

    if ! ensure_daemon_running; then
        echo "错误: 无法启动后台采集服务 netmond.sh。" >&2
        exit 1
    fi

    if [[ "$IS_TTY" -eq 1 ]]; then
        run_tty_loop
    else
        run_non_tty_loop
    fi
}

main "$@"
