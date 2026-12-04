#!/usr/bin/env bash
# ==============================================================================
# 实验二：Linux 系统信息交互式 Shell 菜单脚本
# 功能：支持 A-F 交互选择，查看进程、用户、目录文件、主机/内核/IP、磁盘空间等
# ==============================================================================

set -u

# 打印主菜单（第一行动态显示系统日期：年/月/日）
show_menu() {
    local current_date
    current_date="$(date '+%y/%m/%d')"

    echo "--------------------"
    printf "Linux      %s\n" "$current_date"
    echo "--------------------"
    echo "A:查看进程信息"
    echo "B:查看用户信息"
    echo "C:显示当前工作目录及该目录下的文件列表"
    echo "D:显示计算机名、Linux内核版本、当前IP地址"
    echo "E:显示磁盘空间使用情况"
    echo "F:退出"
    echo "--------------------"
}

# A: 查看进程信息
show_processes() {
    local total_procs
    total_procs="$(ps -e --no-headers | wc -l)"

    echo "=== [A] 进程信息 ==="
    echo "当前系统进程总数: ${total_procs}"
    echo "--- 按 CPU 占用降序排列的前 15 个进程 ---"
    ps -eo pid,ppid,user,%cpu,%mem,stat,comm --sort=-%cpu | head -n 16
}

# B: 查看用户信息
show_users() {
    echo "=== [B] 用户信息 ==="
    echo "[当前用户身份]"
    id

    echo ""
    echo "[当前登录会话]"
    if ! who | grep -q .; then
        echo "(当前无交互登录会话记录)"
    else
        who
    fi

    echo ""
    echo "[系统可登录用户 (/etc/passwd)]"
    awk -F: '($3 == 0 || $3 >= 1000) && $7 !~ /(nologin|false)$/ {
        printf "  %-14s UID=%-6s GID=%-6s HOME=%-22s SHELL=%s\n", $1, $3, $4, $6, $7
    }' /etc/passwd
}

# C: 显示当前工作目录及该目录下的文件列表
show_cwd_files() {
    echo "=== [C] 当前工作目录及文件列表 ==="
    echo "当前工作目录: $(pwd)"
    echo "--- 文件列表 (ls -la) ---"
    ls -la --color=auto
}

# D: 显示计算机名、Linux内核版本、当前IP地址
show_sys_info() {
    local host_name kernel_ver ip_list

    host_name="$(hostname)"
    kernel_ver="$(uname -r)"

    if command -v ip >/dev/null 2>&1; then
        ip_list="$(ip -4 -o addr show scope global 2>/dev/null | awk '{printf "%s (%s)  ", $4, $2}')"
    fi
    if [[ -z "${ip_list:-}" ]]; then
        ip_list="$(hostname -I 2>/dev/null || echo "未检测到活动 IPv4 地址")"
    fi

    echo "=== [D] 主机名、Linux 内核版本与当前 IP 地址 ==="
    echo "计算机名     : ${host_name}"
    echo "Linux内核版本: ${kernel_ver} ($(uname -s) $(uname -m))"
    echo "当前IP地址   : ${ip_list}"
}

# E: 显示磁盘空间使用情况
show_disk_usage() {
    echo "=== [E] 磁盘空间使用情况 ==="
    df -hT
}

# 主循环：打印菜单并处理用户输入（支持 A-F，不区分大小写）
main() {
    local raw_input choice

    while true; do
        show_menu
        printf "请输入选项 [A-F]: "
        if ! IFS= read -r raw_input; then
            echo ""
            echo "检测到输入结束 (EOF)，程序退出。"
            break
        fi

        # 去除首尾空白并转为大写
        choice="${raw_input#"${raw_input%%[![:space:]]*}"}"
        choice="${choice%"${choice##*[![:space:]]}"}"
        choice="${choice^^}"

        echo ""
        case "$choice" in
            A)
                show_processes
                ;;
            B)
                show_users
                ;;
            C)
                show_cwd_files
                ;;
            D)
                show_sys_info
                ;;
            E)
                show_disk_usage
                ;;
            F)
                echo "感谢使用，已退出系统菜单。"
                break
                ;;
            "")
                echo "提示: 输入不能为空，请输入 A-F 中的字母。"
                ;;
            *)
                echo "提示: 无效选项 '${raw_input}'，请输入 A-F 中的字母。"
                ;;
        esac
        echo ""
    done
}

main "$@"
