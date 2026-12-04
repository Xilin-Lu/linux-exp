# Linux Shell 交互式系统信息菜单实验报告

## 1. 实验运行环境证明（openEuler 远程服务器）

本实验全部脚本部署、功能验证与结果采集均在远程 **openEuler 22.03 LTS** 服务器（SSH 主机别名 `grade31`）上完成。通过 `ssh grade31` 登录后执行 `cat /etc/openEuler-release`、`cat /etc/os-release`、`uname -a` 与 `hostnamectl` 验证系统环境，具体参数如下：

| 环境项 | 实测信息 |
| :--- | :--- |
| 操作系统 | `openEuler 22.03 LTS`（`openEuler release 22.03 LTS`） |
| 内核版本 | `Linux 5.10.0-60.139.0.166.oe2203.x86_64` |
| 主机名 | `hcss-ecs-bfbd` |
| 系统架构 | `x86_64`（KVM 虚拟化） |
| 脚本解释器 | GNU Bash（`/bin/bash`） |
| 远程工作目录 | `/home/lin/fin-2` |

下图为通过 `ssh grade31` 连接远程服务器并查验 openEuler 系统信息的终端截屏证明：

![远程服务器运行 openEuler 22.03 LTS 系统环境证明](assets/openeuler_env.png)

---

## 2. 实验题目与要求

设计 Shell 脚本程序，实现命令行交互菜单，运行结果格式如下（详见题目转写文档 [index.md](index.md)）：

```text
--------------------
Linux      23/06/11
--------------------
A:查看进程信息
B:查看用户信息
C:显示当前工作目录及该目录下的文件列表
D:显示计算机名、Linux内核版本、当前IP地址
E:显示磁盘空间使用情况
F:退出
--------------------
```

具体要求：
1. 第一行动态显示当前系统日期：`年/月/日`（如 `26/12/04`）；
2. 根据用户输入对应菜单项字母（`A`–`F`，不区分大小写）执行相应功能；
3. 实验报告包含设计思路与运行结果（含实际运行截图）。

---

## 3. 设计思路与核心实现

### 3.1 总体结构与模块化划分

为提升脚本的可读性、可维护性与容错性，将脚本 [sysmenu.sh](sysmenu.sh) 按职责划分为**菜单渲染模块**、**五项系统信息查询函数**与**主交互分发循环**三部分：

- `show_menu()`：实时调用 `date '+%y/%m/%d'` 获取系统日期，并严格按照题目排版输出菜单框架；
- `show_processes()`、`show_users()`、`show_cwd_files()`、`show_sys_info()`、`show_disk_usage()`：分别封装选项 `A`–`E` 的信息采集与格式化输出；
- `main()`：维护 `while true` 交互主循环，通过 `read` 获取输入、做清洗与大小写归一化，再使用 `case` 语句分发到对应函数；当输入 `F` 或遇到 `EOF` 时正常退出。

### 3.2 各功能选项实现与命令选型

| 选项 | 功能说明 | 核心命令与实现细节 |
| :--- | :--- | :--- |
| **标题行** | 显示系统日期（年/月/日） | 使用 `date '+%y/%m/%d'` 动态格式化输出，与示例 `Linux      23/06/11` 保持一致 |
| **A** | 查看进程信息 | 通过 `ps -e --no-headers \| wc -l` 统计系统总进程数，再以 `ps -eo pid,ppid,user,%cpu,%mem,stat,comm --sort=-%cpu \| head -n 16` 展示按 CPU 占用降序排列的前 15 个进程，避免全量进程刷屏且关键指标完整 |
| **B** | 查看用户信息 | 组合 `id`（当前用户 UID/GID 与所属组）、`who`（当前在线登录终端会话）以及 `awk` 解析 `/etc/passwd`（筛选 `UID=0` 或 `UID>=1000` 且登录 Shell 非 `nologin`/`false` 的可登录用户） |
| **C** | 显示当前工作目录及文件列表 | 调用 `pwd` 输出当前绝对路径，再通过 `ls -la --color=auto` 展示包含隐藏文件、权限、属主、大小与修改时间的详细列表 |
| **D** | 显示计算机名、Linux 内核版本、当前 IP 地址 | 使用 `hostname` 获取计算机名，`uname -r`（辅以 `uname -s`、`uname -m`）获取内核版本与架构；优先通过 `ip -4 -o addr show scope global` 提取有效全局 IPv4 地址及网卡名，并在缺少 `ip` 命令时回退至 `hostname -I` |
| **E** | 显示磁盘空间使用情况 | 调用 `df -hT`，以人类可读单位（`G`/`M`）展示各挂载点的文件系统类型、总容量、已用/可用空间及使用率 |
| **F** | 退出 | 打印退出提示语并通过 `break` 结束主循环，返回退出码 `0` |

### 3.3 输入清洗与容错设计

1. **防转义与防截断读取**：使用 `IFS= read -r raw_input` 按整行读取用户输入，避免反斜杠被解释或空格导致的参数拆分；同时检测 `read` 返回状态，遇到 `Ctrl+D`（`EOF`）时输出提示并安全退出。
2. **空白裁剪与大小写兼容**：借助 Bash 参数展开去除首尾空白并将输入统一转为大写（`${choice^^}`），使用户输入 `a` 或 ` A ` 均可正确触发选项 `A`。
3. **非法输入兜底**：在 `case` 的空串分支与默认 `*` 分支中给出清晰提示，随后自动重新打印菜单等待下一次有效输入，不会因误输入导致脚本异常中断。

### 3.4 完整源代码（`sysmenu.sh`）

```bash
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
```

---

## 4. 运行结果与分析

将 `sysmenu.sh` 部署至远程 openEuler 服务器 `~/fin-2/` 目录并赋予执行权限（`chmod +x ~/fin-2/sysmenu.sh`），随后通过 `ssh grade31` 登录并在交互终端中完整测试各项功能。

### 4.1 选项 A、B、C 与退出（F）运行结果

启动 `./sysmenu.sh` 后，菜单首行正确显示当前系统日期 `Linux      26/12/04`。依次输入 `A`、`B`、`C` 与 `F`：

- **选项 `A`（进程信息）**：准确统计远程主机当前共运行 `111` 个进程，并按 CPU 占用率降序列出 `systemd-hostnam`、`rngd`、`hostguard`、`systemd` 等前 15 个进程的 PID、PPID、用户、CPU/内存占比、状态与命令名；
- **选项 `B`（用户信息）**：显示当前用户 `lin`（`uid=1000`，所属 `wheel` 组）、当前 `pts/0` SSH 登录会话记录，以及 `/etc/passwd` 中可交互登录的系统账号 `root` 与 `lin`；
- **选项 `C`（当前工作目录及文件列表）**：输出当前工作目录 `/home/lin/fin-2` 及 `ls -la` 详细列表（含 `index.md` 与可执行脚本 `sysmenu.sh`）；
- **选项 `F`（退出）**：打印退出提示并平稳返回远程 Shell。

![远程 openEuler 运行结果一：选项 A、B、C 与退出](assets/run_menu_abc.png)

### 4.2 选项 D、E、非法输入容错（Z）与退出（F）运行结果

再次运行 `./sysmenu.sh`，依次测试 `D`、`E`、非法输入 `Z` 与退出 `F`：

- **选项 `D`（计算机名、内核版本与 IP 地址）**：正确展示主机名 `hcss-ecs-bfbd`、openEuler 内核版本 `5.10.0-60.139.0.166.oe2203.x86_64 (Linux x86_64)` 与网卡活动 IPv4 地址 `172.31.11.2/20 (eth0)`；
- **选项 `E`（磁盘空间使用情况）**：清晰展示系统根分区 `/dev/vda1`（`ext4`，总容量 `50G`，已用 `2.7G`，可用 `45G`，使用率 `6%`）以及 `devtmpfs`/`tmpfs` 等临时文件系统的挂载与占用情况；
- **非法输入容错（`Z`）**：输出 `提示: 无效选项 'Z'，请输入 A-F 中的字母。` 并重新渲染菜单，未出现崩溃或异常退出；
- **选项 `F`（退出）**：正常结束程序并退出 SSH 会话。

![远程 openEuler 运行结果二：选项 D、E、非法输入容错与退出](assets/run_menu_def.png)

---

## 5. 实验总结

1. **Shell 模块化编程实践**：通过将菜单展示、各项系统状态查询与主循环解耦为独立函数，使 `sysmenu.sh` 结构清晰、易于扩展与维护。
2. **Linux 系统管理命令综合应用**：在 openEuler 22.03 LTS 环境下综合运用了 `date`、`ps`、`id`、`who`、`awk`、`pwd`、`ls`、`hostname`、`uname`、`ip` 与 `df` 等核心系统命令，实现了轻量级交互式运维状态面板。
3. **交互健壮性保障**：使用 `IFS= read -r` 结合参数展开完成首尾空白裁剪、大小写归一化以及非法输入/EOF 容错，确保脚本在不同交互场景下均稳定可靠。
