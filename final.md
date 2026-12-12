# 第一题：vim 命令

## 1.1 实验运行环境证明（openEuler）

本实验在搭载 **openEuler 22.03 LTS** 操作系统的主机上完成，终端环境查验截屏如下：

![openEuler 运行环境证明](fin-1/oe.png)

## 1.2 d3.c 原文与打开方式

在终端中执行 `vim ./d3.c`（或 `vi d3.c`）打开源文件，并在底行模式输入 `:set nu` 显示行号以便定位各处错误：

![](fin-1/vi-d3.png)

## 1.3 格式修整与缩进调整

1. **删除原文件中混乱的制表符（Tab）**：在普通模式下输入 `:` 进入底行模式，执行全局替换命令 `:%s/\t//g`，清除全文件所有无序缩进的 `\t` 字符：  
![](fin-1/vi-d3-notab.png)  

2. **重构换行与代码层级缩进**：使用 `j`/`k`/`h`/`l` 移动光标、在需要拆分的语句处按 `i`/`a` 回车换行、用 `J` 合并多余断行，随后在普通模式下配合 `>>` / `<<`（或 `gg=G` 全文自动缩进对齐）统一代码块缩进，排版后效果如下：  
![](fin-1/vi-d3-readdtag.png)

## 1.4 错误汇总

经逐行检查，原始 `d3.c` 共存在 **11 处** 语法、语义及逻辑错误，汇总如下：

| 编号 | 原代码位置 / 片段 | 错误类型 | 错误原因与修正方案 |
| :--- | :--- | :--- | :--- |
| 1 | `main()` | 语法规范错误 | 缺少返回值类型说明，C99 及以上标准要求改为 `int main()` |
| 2 | `int n int a[10];` | 语法错误 | 变量声明 `int n` 末尾缺少分号 `;`，应改为 `int n;` |
| 3 | `comp(a,n);` 之后直接定义 `int comp(...)` | 语法错误 | `main()` 函数体缺少闭合右大括号 `}`，应在调用后补齐 `}` |
| 4 | `int comp(int arry, int n)` | 类型错误 | 第一参数实参传入数组首地址，形参写为标量 `int arry`，应改为 `int arry[]` |
| 5 | `for(i=0;i<n;i++) { scanf("%d",&arry[i]);` | 语法错误 | 输入数组的 `for` 循环缺少闭合右大括号 `}`，导致后续循环被错误嵌套 |
| 6 | `if(arry[i]>arry[index])` | 逻辑错误 | 题目要求找**最小值**与首元素交换，`>` 实际在找最大值，应改为 `<` |
| 7 | `arry[0]=arry[index]; temp=arry[0]; arry[index]=temp;` | 逻辑错误 | 先覆盖了 `arry[0]` 导致原首元素值丢失，应先执行 `temp = arry[0];` 再赋值交换 |
| 8 | `print("为数组赋值：\n");` | 函数名拼写错误 | 标准输出函数拼写错误，应改为 `printf` |
| 9 | `int comp(...) { ... return ; }` | 返回类型冲突 | 函数体使用无值返回 `return ;`，但返回类型声明为 `int`，应改为 `void` |
| 10 | `main()` 中调用 `comp(a,n)` 时未见声明 | 编译警告/错误 | `comp` 定义在 `main()` 之后，应在 `main()` 之前添加前置声明 `void comp(int[], int);` |
| 11 | `printf("d  ",arry[i]);` | 格式化输出错误 | 缺少格式转换说明符前缀 `%`，导致直接输出字母 `d` 而非数组元素，应改为 `"%d  "` |

## 1.5 针对每一种错误所执行的 vi 操作

以下均基于 `vi` / `vim` 普通模式与底行模式的标准操作完成（每次在插入模式编辑完成后按 `Esc` 返回普通模式）：

### 1.5.1 补全 `int main()`、变量声明分号 `;` 及闭合 `main()` 的右大括号 `}`（对应错误 1、2、3）
- **vi 操作**：
  1. 在普通模式下输入 `/main` 回车定位到 `main()` 所在行，按 `I`（大写）跳至行首进入插入模式，输入 `int ` 后按 `Esc`；
  2. 按 `j` 下移到 `int n` 所在行，按 `A`（大写）跳至行尾进入插入模式，补充分号 `;` 后按 `Esc`；
  3. 按 `j` 移动至 `comp(a,n);` 所在行，按 `o` 在其下方新起一行并输入 `}` 闭合 `main()` 函数体，按 `Esc` 返回普通模式。

![](fin-1/vi-d3-main.png)

### 1.5.2 修正 `comp` 函数形参类型为数组 `int arry[]`（对应错误 4）
- **vi 操作**：
  1. 输入 `/int comp` 回车定位到 `comp` 函数定义行；
  2. 输入 `fy` 将光标快速移动至 `arry` 末尾字符 `y` 上，按 `a` 在光标后进入插入模式，输入 `[]` 将形参改为 `int arry[]`，按 `Esc` 返回普通模式。

![](fin-1/vi-d3-comp-type.png)

### 1.5.3 补全输入循环 `for` 的闭合右大括号 `}`（对应错误 5）
- **vi 操作**：
  1. 输入 `/scanf` 并按 `n` 定位到 `comp` 函数内的 `scanf("%d",&arry[i]);` 所在行；
  2. 按 `o` 在当前行下方新建一行并进入插入模式，输入 `}` 闭合 `for` 循环块，按 `Esc` 返回普通模式。

![](fin-1/vi-d3-for.png)

### 1.5.4 将找最小值的判断条件 `>` 修改为 `<`（对应错误 6）
- **vi 操作**：
  1. 输入 `/arry\[i\]` 回车定位到 `if(arry[i] > arry[index])` 所在行；
  2. 输入 `f>` 将光标精确定位到 `>` 字符上，在普通模式下直接按 `r<` 单字符替换为 `<`（无需进入插入模式）。

![](fin-1/vi-d3-min.png)

### 1.5.5 修正交换两个元素时的赋值顺序（对应错误 7）
- **vi 操作**：
  1. 输入 `/temp =` 回车定位到 `temp = arry[0];` 所在行；
  2. 在普通模式下按 `dd` 剪切整行 `temp = arry[0];`；
  3. 按 `k` 上移一行到 `arry[0] = arry[index];` 处，按 `P`（大写）将剪切的行粘贴到其上方，使三行顺序变为 `temp = arry[0];` → `arry[0] = arry[index];` → `arry[index] = temp;`。

![](fin-1/vi-d3-swap.png)

### 1.5.6 修正 `print` 拼写错误为 `printf`（对应错误 8）
- **vi 操作**：
  1. 输入 `/print(` 回车定位到 `print("为数组赋值：\n");` 所在行；
  2. 输入 `f(` 将光标移至左括号 `(` 处，按 `i` 进入插入模式输入字母 `f`，使其变为 `printf`，按 `Esc` 返回普通模式。

![](fin-1/vi-d3-printf.png)

### 1.5.7 将 `comp` 函数返回类型由 `int` 修改为 `void`（对应错误 9）
- **vi 操作**：
  1. 输入 `/int comp` 回车定位到 `comp` 函数定义行首的 `int` 单词；
  2. 在普通模式下按 `cw`（change word）删除 `int` 并自动进入插入模式，输入 `void` 后按 `Esc` 返回普通模式。

![](fin-1/vi-d3-comp-t2.png)

### 1.5.8 在 `main()` 之前添加 `comp` 函数的前置声明（对应错误 10）
- **vi 操作**：
  1. 按 `gg` 跳转至文件第 1 行，按 `j` 下移至 `#include<stdio.h>` 所在行；
  2. 按 `o` 在其下方新起一行并进入插入模式，输入函数声明 `void comp(int[], int);`，按 `Esc` 返回普通模式。

![](fin-1/vi-d3-shegnming.png)

### 1.5.9 补全输出格式化占位符 `%d`（对应错误 11）
- **vi 操作**：
  1. 输入 `/"d` 回车定位到输出循环中的 `printf("d  ",arry[i]);` 所在行；
  2. 输入 `fd` 将光标移动到字符 `d` 上，按 `i` 在其前方插入 `%`，将格式串修改为 `"%d  "`，按 `Esc` 返回普通模式。

![](fin-1/vi-d3-pr-d.png)

## 1.6 加入中文注释并保存退出

- **vi 操作**：
  1. 使用 `j`/`k` 依次移动光标到 `void comp(int[], int);`、`int main()`、`void comp(int arry[], int n)` 以及各关键代码段上方；
  2. 按 `O`（大写）在当前行上方插入新行并编写简要中文注释，每处完成后按 `Esc` 返回普通模式；
  3. 全部修改与注释添加完毕后，输入 `:wq` 回车保存文件并退出 `vim`。

![](fin-1/main-comment.png)
![](fin-1/comp-comment.png)

## 1.7 编译与运行结果

在 OpenEuler 机器上执行 `gcc -o ./main ./d3.c` 零错误零警告编译通过，随后执行 `./main` 测试输入 `n = 9` 与数组 `9 8 7 6 1 2 3 4 5`，程序准确将最小值 `1` 与首元素 `9` 交换并输出 `1  8  7  6  9  2  3  4  5`：  

![](fin-1/candr.png)

## 1.8 修改完成的源代码（`d3.c`）

```c
//从键盘输入n个数存放在数组中，将最小值与第一个数交换，输出交换后的n个数。
#include<stdio.h>

// 声明交换和输出的函数
void comp(int[], int);
int main() {
	// 声明数组长度 n 和在栈上开辟定长数组 a
	int n;
	int a[10];
	
	// 提示并输入 n 的值
	printf("为n赋值：\n");
	scanf("%d",&n);

	// 调用函数进行交换操作和输出
	comp(a,n);
}

// 定义交换和输出的函数
void comp(int arry[], int n) {
	// 定义变量 数组下标 i, 数组最小值下标 index, 交换临时变量 temp
	int i,index,temp;
	
	// 输出提示
	printf("为数组赋值：\n");
	
	// 循环输入数组的每一项
	for(i = 0;i < n; i++) {
		scanf("%d",&arry[i]);
	}

	// 遍历数组寻找最小值下标
	for(i = 1, index = 0; i <= n - 1; i++) {
		if(arry[i] < arry[index]) {
			index = i;
		}
	}
	
	// 交换最小值和第一个数
	temp = arry[0];
	arry[0] = arry[index];
	arry[index] = temp;

	// 输出
	for(i = 0;i < n; i++) {
		printf("%d  ",arry[i]);	
	}

	// 函数返回
	return ;
}
```

---

# 第二题：Linux Shell 交互式系统信息菜单

## 2.1 实验运行环境证明（openEuler 远程服务器）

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

![远程服务器运行 openEuler 22.03 LTS 系统环境证明](fin-2/assets/openeuler_env.png)

---

## 2.2 实验题目与要求

设计 Shell 脚本程序，实现命令行交互菜单，运行结果格式如下：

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

## 2.3 设计思路与核心实现

### 2.3.1 总体结构与模块化划分

为提升脚本的可读性、可维护性与容错性，将脚本 `sysmenu.sh` 按职责划分为**菜单渲染模块**、**五项系统信息查询函数**与**主交互分发循环**三部分：

- `show_menu()`：实时调用 `date '+%y/%m/%d'` 获取系统日期，并严格按照题目排版输出菜单框架；
- `show_processes()`、`show_users()`、`show_cwd_files()`、`show_sys_info()`、`show_disk_usage()`：分别封装选项 `A`–`E` 的信息采集与格式化输出；
- `main()`：维护 `while true` 交互主循环，通过 `read` 获取输入、做清洗与大小写归一化，再使用 `case` 语句分发到对应函数；当输入 `F` 或遇到 `EOF` 时正常退出。

### 2.3.2 各功能选项实现与命令选型

| 选项 | 功能说明 | 核心命令与实现细节 |
| :--- | :--- | :--- |
| **标题行** | 显示系统日期（年/月/日） | 使用 `date '+%y/%m/%d'` 动态格式化输出，与示例 `Linux      23/06/11` 保持一致 |
| **A** | 查看进程信息 | 通过 `ps -e --no-headers \| wc -l` 统计系统总进程数，再以 `ps -eo pid,ppid,user,%cpu,%mem,stat,comm --sort=-%cpu \| head -n 16` 展示按 CPU 占用降序排列的前 15 个进程，避免全量进程刷屏且关键指标完整 |
| **B** | 查看用户信息 | 组合 `id`（当前用户 UID/GID 与所属组）、`who`（当前在线登录终端会话）以及 `awk` 解析 `/etc/passwd`（筛选 `UID=0` 或 `UID>=1000` 且登录 Shell 非 `nologin`/`false` 的可登录用户） |
| **C** | 显示当前工作目录及文件列表 | 调用 `pwd` 输出当前绝对路径，再通过 `ls -la --color=auto` 展示包含隐藏文件、权限、属主、大小与修改时间的详细列表 |
| **D** | 显示计算机名、Linux 内核版本、当前 IP 地址 | 使用 `hostname` 获取计算机名，`uname -r`（辅以 `uname -s`、`uname -m`）获取内核版本与架构；优先通过 `ip -4 -o addr show scope global` 提取有效全局 IPv4 地址及网卡名，并在缺少 `ip` 命令时回退至 `hostname -I` |
| **E** | 显示磁盘空间使用情况 | 调用 `df -hT`，以人类可读单位（`G`/`M`）展示各挂载点的文件系统类型、总容量、已用/可用空间及使用率 |
| **F** | 退出 | 打印退出提示语并通过 `break` 结束主循环，返回退出码 `0` |

### 2.3.3 输入清洗与容错设计

1. **防转义与防截断读取**：使用 `IFS= read -r raw_input` 按整行读取用户输入，避免反斜杠被解释或空格导致的参数拆分；同时检测 `read` 返回状态，遇到 `Ctrl+D`（`EOF`）时输出提示并安全退出。
2. **空白裁剪与大小写兼容**：借助 Bash 参数展开去除首尾空白并将输入统一转为大写（`${choice^^}`），使用户输入 `a` 或 ` A ` 均可正确触发选项 `A`。
3. **非法输入兜底**：在 `case` 的空串分支与默认 `*` 分支中给出清晰提示，随后自动重新打印菜单等待下一次有效输入，不会因误输入导致脚本异常中断。


---

## 2.4 运行结果与分析

将 `sysmenu.sh` 部署至远程 openEuler 服务器 `~/fin-2/` 目录并赋予执行权限（`chmod +x ~/fin-2/sysmenu.sh`），随后通过 `ssh grade31` 登录并在交互终端中完整测试各项功能。

### 2.4.1 选项 A、B、C 与退出（F）运行结果

启动 `./sysmenu.sh` 后，菜单首行正确显示当前系统日期 `Linux      26/12/04`。依次输入 `A`、`B`、`C` 与 `F`：

- **选项 `A`（进程信息）**：准确统计远程主机当前共运行 `111` 个进程，并按 CPU 占用率降序列出 `systemd-hostnam`、`rngd`、`hostguard`、`systemd` 等前 15 个进程的 PID、PPID、用户、CPU/内存占比、状态与命令名；
- **选项 `B`（用户信息）**：显示当前用户 `lin`（`uid=1000`，所属 `wheel` 组）、当前 `pts/0` SSH 登录会话记录，以及 `/etc/passwd` 中可交互登录的系统账号 `root` 与 `lin`；
- **选项 `C`（当前工作目录及文件列表）**：输出当前工作目录 `/home/lin/fin-2` 及 `ls -la` 详细列表（含 `index.md` 与可执行脚本 `sysmenu.sh`）；
- **选项 `F`（退出）**：打印退出提示并平稳返回远程 Shell。

![远程 openEuler 运行结果一：选项 A、B、C 与退出](fin-2/assets/run_menu_abc.png)

### 2.4.2 选项 D、E、非法输入容错（Z）与退出（F）运行结果

再次运行 `./sysmenu.sh`，依次测试 `D`、`E`、非法输入 `Z` 与退出 `F`：

- **选项 `D`（计算机名、内核版本与 IP 地址）**：正确展示主机名 `hcss-ecs-bfbd`、openEuler 内核版本 `5.10.0-60.139.0.166.oe2203.x86_64 (Linux x86_64)` 与网卡活动 IPv4 地址 `172.31.11.2/20 (eth0)`；
- **选项 `E`（磁盘空间使用情况）**：清晰展示系统根分区 `/dev/vda1`（`ext4`，总容量 `50G`，已用 `2.7G`，可用 `45G`，使用率 `6%`）以及 `devtmpfs`/`tmpfs` 等临时文件系统的挂载与占用情况；
- **非法输入容错（`Z`）**：输出 `提示: 无效选项 'Z'，请输入 A-F 中的字母。` 并重新渲染菜单，未出现崩溃或异常退出；
- **选项 `F`（退出）**：正常结束程序并退出 SSH 会话。

![远程 openEuler 运行结果二：选项 D、E、非法输入容错与退出](fin-2/assets/run_menu_def.png)

---

## 2.5 实验总结

1. **Shell 模块化编程实践**：通过将菜单展示、各项系统状态查询与主循环解耦为独立函数，使 `sysmenu.sh` 结构清晰、易于扩展与维护。
2. **Linux 系统管理命令综合应用**：在 openEuler 22.03 LTS 环境下综合运用了 `date`、`ps`、`id`、`who`、`awk`、`pwd`、`ls`、`hostname`、`uname`、`ip` 与 `df` 等核心系统命令，实现了轻量级交互式运维状态面板。
3. **交互健壮性保障**：使用 `IFS= read -r` 结合参数展开完成首尾空白裁剪、大小写归一化以及非法输入/EOF 容错，确保脚本在不同交互场景下均稳定可靠。

---

## 2.6 完整源代码（`sysmenu.sh`）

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

# 第三题：C 语言命令行交互菜单

## 3.1 实验运行环境证明（openEuler 远程服务器）

本实验全部源码部署、Makefile 编译构建、程序交互运行、日志落盘与 GDB 调试验证均在远程 **openEuler 22.03 LTS** 服务器（SSH 主机别名 `grade31`）上完成。通过 `ssh grade31` 登录后执行 `cat /etc/openEuler-release`、`cat /etc/os-release`、`uname -a` 与 `hostnamectl` 验证系统环境，具体参数如下：

| 环境项 | 实测信息 |
| :--- | :--- |
| 操作系统 | `openEuler 22.03 LTS`（`openEuler release 22.03 LTS`） |
| 内核版本 | `Linux 5.10.0-60.139.0.166.oe2203.x86_64` |
| 主机名 | `hcss-ecs-bfbd` |
| 系统架构 | `x86_64`（KVM 虚拟化） |
| 编译与调试工具 | `gcc (GCC) 10.3.1`、`GNU Make 4.3`、`GNU gdb (GDB) openEuler 11.1-7.oe2203` |
| 远程工作目录 | `/home/lin/fin-3` |

下图为通过 `ssh grade31` 连接远程服务器并查验 openEuler 系统信息的终端截屏证明：

![远程服务器运行 openEuler 22.03 LTS 系统环境证明](fin-3/assets/openeuler_env.png)

---

## 3.2 实验题目与要求

使用 C 语言设计命令行交互菜单程序，根据用户输入实现对应系统信息查询功能，菜单格式如下：

```text
-------------------
C         交互菜单
-------------------
A:查看CPU硬件信息
B:查看进程运行信息
C:查看内存硬件信息、内存使用信息
D:查看存储设备硬件信息、存储设备使用信息
E:查看系统版本信息
F:退出
-------------------
```

具体要求：
1. 将用户输入选项、执行时间与显示信息写入 `log.txt`；
2. 使用 `Makefile` 管理项目（拆分编写在多个 `.c`、`.h` 源文件中）；
3. 使用 `gcc`、`gdb` 进行编译和调试；
4. 截屏展示运行过程和部分调试过程；
5. 实验报告应包含文件依赖关系图、设计思路、编译和执行结果。

---

## 3.3 项目结构与文件依赖关系图

### 3.3.1 项目目录结构

本项目采用清晰的分层模块化组织方式，将头文件、源文件、编译中间产物与图片资源分别存放：

```text
fin-3/
├── Makefile                  # 项目构建与调试管理脚本
├── sysmenu                   # 编译链接生成的可执行程序
├── log.txt                   # 运行时自动追加写入的交互日志
├── task.md                   # 实验题目说明
├── exp.md                    # 本实验报告
├── include/                  # 头文件目录
│   ├── common.h              # 公共常量（日志路径、缓冲区大小）
│   ├── cmd_util.h            # 命令捕获与文件读取工具接口
│   ├── logger.h              # 日志记录模块接口
│   ├── sysinfo.h             # A~E 系统信息查询模块接口
│   └── menu.h                # 交互菜单展示、输入解析与分发接口
├── src/                      # C 源文件目录
│   ├── main.c                # 程序入口与主循环控制
│   ├── menu.c                # 菜单打印、输入清洗与 switch 调度
│   ├── sysinfo.c             # CPU、进程、内存、存储、系统版本查询实现
│   ├── logger.c              # 获取本地时间戳并追加写入 log.txt
│   └── cmd_util.c            # popen 输出捕获、安全缓冲拼接、sysfs/proc 读取
├── build/                    # 编译中间目标文件 (.o) 目录
└── assets/                   # Graphviz 源码与报告配图
    ├── openeuler_env.png     # 远程 openEuler 22.03 LTS 运行环境证明截图
    ├── dependency.dot        # Graphviz 文件依赖关系图源码
    ├── dependency.png        # 渲染生成的文件依赖关系图
    ├── build_run.png         # 远程 openEuler Makefile 编译过程截图
    ├── run_menu_1.png        # 远程运行过程截图（选项 A/B/C/F）
    ├── run_menu_2.png        # 远程运行过程截图（选项 D/E/非法输入/F 与 log.txt）
    └── gdb_debug.png         # 远程 GDB 调试过程截图
```

### 3.3.2 文件依赖关系图

文件依赖与构建关系图使用 Graphviz（`assets/dependency.dot`）绘制，通过命令 `dot -Tpng -Gdpi=200 assets/dependency.dot -o assets/dependency.png` 渲染输出：

![项目文件依赖与构建关系图](fin-3/assets/dependency.png)

### 3.3.3 模块依赖与职责说明

| 目标文件 | 依赖的源文件与头文件 | 核心职责 |
| :--- | :--- | :--- |
| `build/main.o` | `src/main.c`、`include/common.h`、`include/menu.h` | 程序入口，维护交互循环并处理 EOF 异常退出 |
| `build/menu.o` | `src/menu.c`、`include/common.h`、`include/menu.h`、`include/sysinfo.h`、`include/logger.h` | 打印菜单、读取与标准化用户输入、分发 A–F 功能并触发日志记录 |
| `build/sysinfo.o` | `src/sysinfo.c`、`include/common.h`、`include/sysinfo.h`、`include/cmd_util.h` | 实现选项 A–E 对应的硬件及系统运行状态采集 |
| `build/logger.o` | `src/logger.c`、`include/common.h`、`include/logger.h` | 获取精确到秒的执行时间，按统一格式追加写入 `log.txt` |
| `build/cmd_util.o` | `src/cmd_util.c`、`include/cmd_util.h` | 封装 `popen()` 命令输出捕获、`vsnprintf()` 安全拼接与单行内核文件读取 |

---

## 3.4 设计思路与核心实现

### 3.4.1 总体架构与解耦思路

为满足多文件协作与高可维护性要求，系统按“**控制入口 → 交互调度 → 业务采集 / 日志落盘 → 底层工具**”四层拆分，呈无环依赖（DAG）：

1. **输出与日志一致性设计**：如果直接用 `system()` 打印系统信息，标准输出无法同步写入 `log.txt`。因此本设计在 `src/cmd_util.c` 中封装 `run_command_append()`（基于 `popen()` + `fgets()`）和 `append_text()`（基于 `vsnprintf()`），先将所有查询结果统一汇入缓冲区 `output_buf`，再由 `handle_menu_choice()` 一次打印到终端并原样交给 `log_interaction()` 写入 `log.txt`，保证屏幕显示与日志记录完全一致且杜绝缓冲区溢出。
2. **输入健壮性与容错处理**：`read_user_input()` 使用 `fgets()` 整行读取而非 `scanf("%c")`，避免残留换行符影响下一轮菜单输入；自动去除首尾空白，兼容大小写输入（如 `a` 自动归一化为 `A`），对多字符输入、非法字母、空行及 `EOF` 均提供安全提示并记录日志。

### 3.4.2 各菜单选项（A–F）采集方案

| 选项 | 功能名称 | 数据源与实现方式 |
| :--- | :--- | :--- |
| **A** | 查看 CPU 硬件信息 | 调用 `lscpu`（过滤冗长的 `Flags:` 与 `Vulnerability ` 条目），展示架构、位宽、地址宽度、逻辑核/物理核/线程数、型号、虚拟化类型及 L1/L2/L3 缓存信息 |
| **B** | 查看进程运行信息 | 通过 `ps -e --no-headers \| wc -l` 统计系统总进程数，再调用 `ps -eo pid,ppid,user,%cpu,%mem,stat,comm --sort=-%cpu \| head -n 16` 展示按 CPU 占用降序的前 15 个进程 |
| **C** | 查看内存硬件与使用信息 | 硬件信息采用 `lsmem --summary`（在线/离线总内存与内存块大小，无需 root 权限）；使用信息结合 `free -h` 与 `/proc/meminfo` 核心字段（`MemTotal`/`MemFree`/`MemAvailable`/`Buffers`/`Cached`/`SwapTotal`/`SwapFree`） |
| **D** | 查看存储设备硬件与使用信息 | 硬件信息使用 `lsblk -o NAME,SIZE,TYPE,TRAN,ROTA,MODEL`，并遍历 `/sys/block/*/device/{model,name}` 补充物理块设备硬件型号标识；使用信息调用 `df -hT -x tmpfs -x devtmpfs -x squashfs` 并对重复挂载设备去重 |
| **E** | 查看系统版本信息 | 组合 `uname -a`、`/etc/os-release` 关键发行版字段以及 `/proc/version` 内核编译信息 |
| **F** | 退出 | 输出告别提示、将退出记录写入 `log.txt`，并置主循环标志 `*running = 0` 正常结束 |

### 3.4.3 日志记录格式设计（`src/logger.c`）

日志模块通过 `time()` 与线程安全的 `localtime_r()` + `strftime("%Y-%m-%d %H:%M:%S")` 生成执行时间戳，以追加模式（`"a"`）写入 `log.txt`。每条记录均包含明确分隔线、执行时间、用户输入选项（含功能名称）与完整显示信息：

```c
fprintf(fp, "============================================================\n");
fprintf(fp, "执行时间: %s\n", time_buf);
fprintf(fp, "用户输入选项: %s (%s)\n", input_str, action_str);
fprintf(fp, "显示信息:\n%s", output_str);
```

### 3.4.4 `Makefile` 项目管理设计

`Makefile` 选用 `gcc -Wall -Wextra -g -O0 -Iinclude`：
- `-Wall -Wextra` 开启严格编译警告检查；
- `-g -O0` 保留完整 DWARF 调试符号并关闭指令重排优化，便于 `gdb` 单步调试与变量查看；
- 显式声明每个 `.o` 文件对应的 `.c` 与 `.h` 依赖，支持精确增量编译，同时提供 `all`、`run`、`debug`、`clean`、`distclean` 等常用目标。

```makefile
CC      := gcc
CFLAGS  := -Wall -Wextra -g -O0 -Iinclude
TARGET  := sysmenu
BUILD   := build

OBJS := \
	$(BUILD)/main.o \
	$(BUILD)/menu.o \
	$(BUILD)/sysinfo.o \
	$(BUILD)/logger.o \
	$(BUILD)/cmd_util.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^
```

---

## 3.5 编译过程与结果

将项目源码与 `Makefile` 部署至远程 openEuler 服务器 `~/fin-3` 目录，通过 `ssh grade31` 登录后执行 `make clean && make` 进行全量清洁编译，并检查生成的目标文件与可执行文件。在 `gcc (GCC) 10.3.1` 与 `-Wall -Wextra` 下，全部 5 个模块均零警告、零错误完成编译并链接为可执行程序 `sysmenu`（`33K`）：

![远程 openEuler Makefile 编译过程与产物截图](fin-3/assets/build_run.png)

同时在远程主机上验证了增量编译机制：仅更新 `src/sysinfo.c` 时间戳后再次执行 `make`，构建系统仅重新编译 `build/sysinfo.o` 并重新链接 `sysmenu`，其余未改动模块保持缓存，符合预期依赖规则。

---

## 3.6 程序运行过程与结果展示

### 3.6.1 交互运行过程（选项 A、B、C 与 F）

通过 `ssh grade31` 登录远程 openEuler 服务器，在 `~/fin-3` 下运行 `./sysmenu`，依次输入 `A`（CPU 硬件信息：`x86_64`、2 核、KVM 全虚拟化、L1/L2/L3 缓存）、`B`（进程运行信息：系统总进程数 `110` 及按 CPU 占用排序的前 15 个进程）、`C`（内存硬件与使用信息：`lsmem` 展示 `4G` 在线内存与 `128M` 内存块，`free -h` 与 `/proc/meminfo` 展示当前占用详情）及 `F`（退出），菜单渲染与各项数据输出清晰完整：

![远程 openEuler 运行过程截图一：选项 A、B、C 与退出](fin-3/assets/run_menu_1.png)

### 3.6.2 交互运行过程（选项 D、E、非法输入 Z、F 与日志验证）

再次登录远程 openEuler 服务器运行 `./sysmenu`，依次测试 `D`（存储设备硬件与使用信息：展示 `50G` 磁盘 `vda`/`vda1` 与 `ext4` 根分区使用率 `6%`）、`E`（系统版本信息：展示 `openEuler 22.03 LTS` 与内核 `5.10.0-60.139.0.166.oe2203.x86_64`）、`Z`（非法选项容错处理）和 `F`（退出），随后在远程终端执行 `grep -E '^(执行时间|用户输入选项):' log.txt && tail -n 16 log.txt`，确认全部交互记录均已准确追加落盘：

![远程 openEuler 运行过程截图二：选项 D、E、非法输入与 log.txt 验证](fin-3/assets/run_menu_2.png)

### 3.6.3 `log.txt` 记录内容摘录

以下为远程 openEuler 运行后生成的 `log.txt` 开头部分实录（含执行时间、用户输入选项及完整显示信息）：

```text
============================================================
执行时间: 2026-12-04 22:40:33
用户输入选项: A (查看CPU硬件信息)
显示信息:
[CPU 硬件信息]
Architecture:                       x86_64
CPU op-mode(s):                     32-bit, 64-bit
Address sizes:                      42 bits physical, 48 bits virtual
Byte Order:                         Little Endian
CPU(s):                             2
On-line CPU(s) list:                0,1
Vendor ID:                          GenuineIntel
Model name:                         General Purpose Processor
CPU family:                         6
Model:                              106
Thread(s) per core:                 2
Core(s) per socket:                 1
Socket(s):                          1
Stepping:                           6
BogoMIPS:                           5600.01
Hypervisor vendor:                  KVM
Virtualization type:                full
L1d cache:                          48 KiB (1 instance)
L1i cache:                          32 KiB (1 instance)
L2 cache:                           1.3 MiB (1 instance)
L3 cache:                           57 MiB (1 instance)
NUMA node(s):                       1
NUMA node0 CPU(s):                  0,1
============================================================
```

---

## 3.7 GDB 调试过程

通过 `ssh grade31` 登录远程 openEuler 服务器，在 `~/fin-3` 下使用 `gdb -q ./sysmenu`（`GNU gdb (GDB) openEuler 11.1-7.oe2203`）对带调试符号的可执行文件开展动态调试，验证关键控制流与参数传递：

1. **设置断点**：分别在主入口 `main`（`src/main.c:7`）、菜单分发函数 `handle_menu_choice`（`src/menu.c:51`）与日志函数 `log_interaction`（`src/logger.c:11`）设置断点，并通过 `info breakpoints` 确认断点列表；
2. **启动与单步跟踪**：执行 `run` 命中 `main` 断点（`int running = 1;`）后，使用 `next` 单步执行至 `char choice = '\0';`，再执行 `continue` 进入菜单交互并输入选项 `E`；
3. **变量与调用栈检查**：命中 `handle_menu_choice` 断点后，通过 `print choice` 确认参数值为 `69 'E'`，`print raw_input` 确认字符串为 `"E"`，`backtrace 3` 查看调用栈 `#0 handle_menu_choice <- #1 main (src/main.c:21)`；
4. **日志参数验证与正常退出**：继续执行至 `log_interaction` 断点，通过 `print action_name` 验证操作标题为 `"查看系统版本信息"`，同时可见 `display_output` 已完整捕获 openEuler 22.03 LTS 的系统版本信息；随后输入 `F` 验证退出分支 `choice = 70 'F'`，执行 `disable breakpoints` 与 `continue` 观察程序以 `[Inferior 1 (process 4481) exited normally]` 正常结束。

![远程 openEuler GDB 断点调试、变量与调用栈检查截图](fin-3/assets/gdb_debug.png)

---

## 3.8 实验总结

1. **openEuler 远程开发与验证**：全流程在远程 openEuler 22.03 LTS 服务器上完成源码构建、交互运行、日志落盘与 GDB 调试，验证了代码在标准企业级 Linux 发行版上的良好可移植性。
2. **多文件模块化开发**：将菜单展示、系统信息采集、命令捕获与日志记录解耦至独立的 `.h`/`.c` 文件中，降低了模块耦合度；配合 Graphviz 绘制依赖关系图，可以直观审视各文件的 `#include` 与编译链接依赖。
3. **Makefile 自动化构建**：通过显式声明头文件依赖关系并配合 `-Wall -Wextra -g -O0` 选项，既实现了严格的代码质量检查和高效增量编译，又为后续 GDB 调试提供了完整符号支持。
4. **Linux 系统信息采集与日志同步**：通过封装 `popen()` 管道读取与 `/proc`、`/sys` 内核虚拟文件系统接口，在非 root 环境下准确采集了 CPU、进程、内存、存储及内核版本信息，并确保终端展示与 `log.txt` 日志内容完全一致。
5. **GDB 调试实践**：借助断点、单步执行、变量检查和调用栈回溯，能够清晰验证多模块间的参数传递与状态变更，显著提升了排错与程序验证效率。

---

## 3.9 完整源代码

### 3.9.1 `Makefile`

```makefile
# ==============================================================================
# 实验三：C 语言命令行交互菜单项目 Makefile 构建脚本
# 功能：
#   - 管理多文件 C 项目（include/*.h 与 src/*.c）的增量编译与链接
#   - 启用严格编译警告检查（-Wall -Wextra）及完整 GDB 调试符号（-g -O0）
#   - 提供 all / run / debug / clean / distclean 等常用构建与维护目标
# ==============================================================================

# 编译器与编译选项配置
#   -Wall -Wextra : 开启全面的语法与潜在缺陷警告检查
#   -g -O0        : 生成 DWARF 调试信息并关闭编译优化，方便 gdb 单步跟踪与变量查看
#   -Iinclude     : 将 include/ 目录加入头文件搜索路径
CC      := gcc
CFLAGS  := -Wall -Wextra -g -O0 -Iinclude

# 最终可执行文件名与编译中间产物存放目录
TARGET  := sysmenu
BUILD   := build

# 参与最终链接的全部目标文件 (.o) 列表
OBJS := \
	$(BUILD)/main.o \
	$(BUILD)/menu.o \
	$(BUILD)/sysinfo.o \
	$(BUILD)/logger.o \
	$(BUILD)/cmd_util.o

# 声明伪目标，防止工作目录中存在同名文件时导致规则失效
.PHONY: all run debug clean distclean

# 默认构建目标：生成最终可执行程序 sysmenu
all: $(TARGET)

# 链接规则：将所有目标文件 ($^) 链接为可执行程序 ($@)
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# 目录创建规则：按需创建 build/ 目录以存放 .o 中间目标文件
$(BUILD):
	mkdir -p $(BUILD)

# 各模块编译规则（显式声明 .c 与对应 .h 依赖，确保头文件改动也能精确触发增量重编）
# 注：使用 order-only 前置条件 "| $(BUILD)"，避免目录时间戳更新引发不必要的全量重编

# 主入口模块：依赖公共常量与菜单接口
$(BUILD)/main.o: src/main.c include/common.h include/menu.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

# 菜单交互与分发模块：依赖公共常量、菜单、系统信息查询与日志记录接口
$(BUILD)/menu.o: src/menu.c include/common.h include/menu.h include/sysinfo.h include/logger.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

# 系统信息采集模块：依赖公共常量、系统信息接口与底层命令/文件工具接口
$(BUILD)/sysinfo.o: src/sysinfo.c include/common.h include/sysinfo.h include/cmd_util.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

# 日志持久化模块：依赖公共常量与日志接口
$(BUILD)/logger.o: src/logger.c include/common.h include/logger.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

# 底层命令与文件工具模块：仅依赖自身头文件，保持最底层无环依赖
$(BUILD)/cmd_util.o: src/cmd_util.c include/cmd_util.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

# 快捷运行目标：确保完成编译后启动交互菜单程序
run: $(TARGET)
	./$(TARGET)

# 快捷调试目标：确保完成编译后使用 gdb 加载可执行文件进入调试模式
debug: $(TARGET)
	gdb ./$(TARGET)

# 常规清理目标：删除中间目标文件目录与可执行程序（保留 log.txt 运行日志）
clean:
	rm -rf $(BUILD) $(TARGET)

# 彻底清理目标：在 clean 基础上同时删除交互日志文件 log.txt
distclean: clean
	rm -f log.txt
```

### 3.9.2 `include/common.h`

```c
/**
 * @file common.h
 * @brief 项目全局公共配置与常量定义头文件
 *
 * 本文件集中声明命令行交互菜单系统各模块共用的宏常量，包括：
 *   - 交互日志文件的默认输出路径
 *   - 系统信息查询结果的统一缓冲区容量
 *   - 用户单行输入读取缓冲区容量
 * 通过集中管理公共常量，避免在多个源文件中出现硬编码魔法数字，
 * 便于统一调整缓冲规模与日志文件名。
 */

#ifndef COMMON_H
#define COMMON_H

/**
 * @def LOG_FILE_PATH
 * @brief 交互日志文件路径
 *
 * 每次用户执行菜单选项（包含合法选项 A-F 与非法输入）后，
 * 日志模块都会将执行时间、用户输入与完整显示信息追加写入该文件。
 */
#define LOG_FILE_PATH "log.txt"

/**
 * @def INFO_BUF_SIZE
 * @brief 系统信息查询结果缓冲区大小（单位：字节，16 KiB）
 *
 * 用于承载单次菜单查询（如 lscpu、ps、lsmem/free、lsblk/df、uname 等）
 * 汇总后的完整输出文本，保证终端打印内容与写入 log.txt 的内容完全一致。
 */
#define INFO_BUF_SIZE 16384

/**
 * @def INPUT_BUF_SIZE
 * @brief 用户标准输入行缓冲区大小（单位：字节）
 *
 * 配合 fgets() 整行读取用户输入，足够容纳正常选项字符以及多余空白或误输入文本，
 * 防止残留换行符干扰下一轮交互。
 */
#define INPUT_BUF_SIZE 128

#endif /* COMMON_H */
```

### 3.9.3 `include/cmd_util.h`

```c
/**
 * @file cmd_util.h
 * @brief 底层命令输出捕获、安全文本拼接与内核文件读取工具接口声明
 *
 * 本模块位于项目依赖层次的最底层，不依赖其他业务模块，专门负责：
 *   1. 安全地向定长字符串缓冲区格式化追加文本，防止缓冲区溢出；
 *   2. 通过 POSIX popen() 管道执行 Linux 系统命令并捕获标准输出；
 *   3. 读取 /proc 或 /sys 等内核虚拟文件系统中的首行文本信息。
 */

#ifndef CMD_UTIL_H
#define CMD_UTIL_H

#include <stddef.h> /* 提供 size_t 无符号长度类型定义 */

/**
 * @brief 向定长字符串缓冲区末尾安全地追加格式化文本（类似 printf 语法）
 *
 * 内部先计算缓冲区当前已使用长度，再调用 vsnprintf() 将格式化结果写入剩余空间，
 * 确保写入字节数不会越界，且结果始终以 '\0' 结尾。
 *
 * @param buf      目标字符串缓冲区指针（调用前必须为合法的以 '\0' 结尾的字符串）
 * @param buf_size 目标缓冲区总容量（字节数）
 * @param fmt      printf 风格的格式化控制字符串
 * @param ...      与 fmt 对应的可变参数列表
 * @return int     成功返回 0；参数非法、缓冲区已满或格式化失败返回 -1
 */
int append_text(char *buf, size_t buf_size, const char *fmt, ...);

/**
 * @brief 执行指定的 Shell 命令，并将其标准输出逐行追加至目标缓冲区
 *
 * 通过 popen(cmd, "r") 建立只读管道，循环使用 fgets() 读取命令输出并调用
 * append_text() 拼接到 buf 中；若缓冲区写满则提前停止读取并安全关闭管道。
 * 相比直接调用 system()，该方式能够同步捕获文本，供屏幕打印与日志落盘复用。
 *
 * @param cmd      待执行的 Shell 命令字符串
 * @param buf      用于接收命令输出的目标缓冲区
 * @param buf_size 目标缓冲区总容量（字节数）
 * @return int     管道正常执行并关闭返回 0；参数非法、popen 失败或 pclose 异常返回 -1
 */
int run_command_append(const char *cmd, char *buf, size_t buf_size);

/**
 * @brief 读取指定文本文件的第一行内容，并去除末尾换行符与尾随空格
 *
 * 常用于直接读取 Linux 内核伪文件系统（如 /proc/version、/sys/block/<dev>/device/model）
 * 中的单行属性字符串，避免不必要的外部进程开销。
 *
 * @param path     待读取的文件路径
 * @param out      存放读取结果的输出缓冲区
 * @param out_size 输出缓冲区总容量（字节数）
 * @return int     成功读到非空内容返回 0；文件无法打开、为空或读取失败返回 -1
 */
int read_first_line(const char *path, char *out, size_t out_size);

#endif /* CMD_UTIL_H */
```

### 3.9.4 `include/logger.h`

```c
/**
 * @file logger.h
 * @brief 交互日志记录模块接口声明
 *
 * 本模块负责将每一次菜单交互的详细信息（包括精确到秒的本地执行时间、
 * 用户原始输入选项、对应的功能中文名称以及终端实际展示的完整输出内容）
 * 以统一格式追加写入 LOG_FILE_PATH（即 log.txt）中，满足实验可追溯要求。
 */

#ifndef LOGGER_H
#define LOGGER_H

/**
 * @brief 将单次菜单交互记录追加写入日志文件 log.txt
 *
 * 写入格式包含上下分隔线、本地时间戳（YYYY-MM-DD HH:MM:SS）、用户输入选项与
 * 功能说明，以及完整的显示文本。即使传入指针为 NULL 或空字符串，内部也会做
 * 安全兜底替换，不会引发空指针解引用。
 *
 * @param raw_input      用户输入的原始字符串（已去除首尾空白；若为空则记为 "<空输入>"）
 * @param action_name    与该选项对应的功能描述名称（如 "查看CPU硬件信息"、"无效选项"）
 * @param display_output 本次操作输出到终端的完整信息字符串
 * @return int           日志写入并关闭成功返回 0；无法打开日志文件时返回 -1
 */
int log_interaction(const char *raw_input, const char *action_name, const char *display_output);

#endif /* LOGGER_H */
```

### 3.9.5 `include/menu.h`

```c
/**
 * @file menu.h
 * @brief 命令行交互菜单展示、用户输入解析与功能分发模块接口声明
 *
 * 本模块充当系统的“交互调度层”，向上为 main.c 提供简洁的菜单渲染、
 * 输入读取与选项处理接口，向下协同 sysinfo 模块采集系统状态、调用
 * logger 模块持久化交互日志，实现界面控制与具体业务逻辑的解耦。
 */

#ifndef MENU_H
#define MENU_H

#include <stddef.h> /* 提供 size_t 无符号长度类型定义 */

/**
 * @brief 向标准输出打印符合实验格式要求的命令行交互主菜单
 *
 * 依次展示标题栏“C 交互菜单”及选项 A~F 的功能说明与上下分隔线。
 */
void print_menu(void);

/**
 * @brief 从标准输入读取一行用户选择，并完成空白裁剪与大小写标准化
 *
 * 使用 fgets() 整行读取，避免 scanf() 残留换行符的问题：
 *   - 去除首尾所有空白字符后，将清洗后的原始输入存入 raw_buf；
 *   - 若有效长度恰好为 1 个字符，则将其转换为大写字母写入 *normalized_choice；
 *   - 若为空行或多字符输入，则将 *normalized_choice 置为 '?' 交由上层按无效选项处理。
 *
 * @param raw_buf           存放去空白后原始输入的缓冲区
 * @param buf_size          raw_buf 缓冲区总容量（字节数）
 * @param normalized_choice 输出参数，存放标准化后的单字符选项（如 'A'~'F' 或 '?'）
 * @return int              成功读取一行返回 1；遇到文件结束符（EOF / Ctrl+D）或读取错误返回 0
 */
int read_user_input(char *raw_buf, size_t buf_size, char *normalized_choice);

/**
 * @brief 根据标准化后的菜单选项调度对应查询功能、打印结果并记录日志
 *
 * 通过 switch-case 分发 A~F 及默认非法选项：
 *   - A~E 调用 sysinfo 模块对应查询函数将结果写入统一缓冲区；
 *   - F 写入告别信息并将 *running 置为 0，通知主循环正常结束；
 *   - 其他输入生成友好的错误提示信息；
 * 最终将缓冲区内容输出到屏幕，并原样传递给 log_interaction() 写入 log.txt。
 *
 * @param raw_input 用户清洗后的原始输入文本（用于错误提示和日志记录）
 * @param choice    经 read_user_input() 标准化后的单字符选项
 * @param running   指向主循环运行标志位的指针；当用户选择 'F' 时将其置为 0
 * @return int      返回底层 log_interaction() 的执行结果（0 表示日志写入成功，-1 表示失败）
 */
int handle_menu_choice(const char *raw_input, char choice, int *running);

#endif /* MENU_H */
```

### 3.9.6 `include/sysinfo.h`

```c
/**
 * @file sysinfo.h
 * @brief Linux 系统硬件与运行状态信息查询模块接口声明
 *
 * 本模块封装菜单选项 A~E 对应的五大核心信息采集函数，所有查询结果均不直接打印，
 * 而是格式化写入调用方提供的定长缓冲区 buf 中，由上层菜单模块统一输出并落盘至
 * log.txt，从而保证屏幕显示内容与日志记录内容完全一致。
 */

#ifndef SYSINFO_H
#define SYSINFO_H

#include <stddef.h> /* 提供 size_t 无符号长度类型定义 */

/**
 * @brief 选项 A：查询并采集 CPU 硬件信息
 *
 * 调用 lscpu 并过滤冗长的 Flags 与 Vulnerability 条目，获取架构、位宽、
 * 核数/线程数、型号、虚拟化类型及各级缓存等关键硬件参数。
 *
 * @param buf      用于存放查询结果的字符串缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；缓冲区指针为空或容量为 0 返回 -1
 */
int query_cpu_info(char *buf, size_t buf_size);

/**
 * @brief 选项 B：查询并采集系统进程运行信息
 *
 * 统计当前系统总进程数，并按 CPU 占用率降序采集前 15 个活跃进程的
 * PID、PPID、所属用户、CPU/内存占比、运行状态及命令名称。
 *
 * @param buf      用于存放查询结果的字符串缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；缓冲区指针为空或容量为 0 返回 -1
 */
int query_process_info(char *buf, size_t buf_size);

/**
 * @brief 选项 C：查询并采集内存硬件信息与内存使用信息
 *
 * 硬件层面通过 lsmem --summary 获取内存块大小与在线/离线总内存；
 * 使用层面结合 free -h 与 /proc/meminfo 关键字段展示内存和交换分区占用情况。
 *
 * @param buf      用于存放查询结果的字符串缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；缓冲区指针为空或容量为 0 返回 -1
 */
int query_memory_info(char *buf, size_t buf_size);

/**
 * @brief 选项 D：查询并采集存储设备硬件信息与磁盘空间使用信息
 *
 * 硬件层面结合 lsblk 块设备拓扑与 /sys/block 设备型号/名称属性展示磁盘信息；
 * 使用层面通过 df -hT（排除 tmpfs/devtmpfs/squashfs 并按设备去重）展示真实分区容量占用。
 *
 * @param buf      用于存放查询结果的字符串缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；缓冲区指针为空或容量为 0 返回 -1
 */
int query_storage_info(char *buf, size_t buf_size);

/**
 * @brief 选项 E：查询并采集操作系统与内核版本信息
 *
 * 组合 uname -a（内核与主机信息）、/etc/os-release（发行版名称与版本号）
 * 以及 /proc/version（内核编译环境与构建时间）生成完整版本摘要。
 *
 * @param buf      用于存放查询结果的字符串缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；缓冲区指针为空或容量为 0 返回 -1
 */
int query_system_version(char *buf, size_t buf_size);

#endif /* SYSINFO_H */
```

### 3.9.7 `src/main.c`

```c
/**
 * @file main.c
 * @brief 命令行交互菜单程序入口模块
 *
 * 本文件仅负责程序的顶层生命周期控制与主交互循环驱动：
 *   1. 初始化循环状态标志与用户输入缓冲区；
 *   2. 反复展示主菜单并等待用户输入选项；
 *   3. 检测到标准输入结束（EOF / Ctrl+D）时安全退出；
 *   4. 将有效输入行交由 menu 模块分发处理，直至用户选择 F（退出）。
 */

#include "common.h" /* 引入 INPUT_BUF_SIZE 等全局缓冲区大小常量 */
#include "menu.h"   /* 引入 print_menu、read_user_input、handle_menu_choice 菜单接口 */

#include <stdio.h>  /* 引入 printf、fflush、stdout 等标准 I/O 接口 */

/**
 * @brief 程序主入口函数
 *
 * 维护基于 running 标志位的交互主循环，每轮依次执行：
 * “打印菜单 -> 输出提示符 -> 整行读取输入 -> 分发业务并写入日志”。
 *
 * @return int 程序正常退出返回 0
 */
int main(void) {
    /* 主循环控制标志：1 表示继续交互，0 表示用户已选择退出（选项 F） */
    int running = 1;
    /* 保存去除首尾空白后的用户原始输入文本，供错误提示与日志记录使用 */
    char raw_input[INPUT_BUF_SIZE];
    /* 保存标准化后的单字符大写选项（如 'A'~'F'，非法或空输入时为 '?'） */
    char choice = '\0';

    /* 进入交互主循环，直至用户选择 F 或标准输入流到达 EOF */
    while (running) {
        /* 1. 打印交互主菜单界面 */
        print_menu();

        /* 2. 输出输入提示符，并主动刷新 stdout，确保无换行符时提示也能立即显示 */
        printf("请输入选项 (A-F): ");
        fflush(stdout);

        /* 3. 整行读取并标准化用户输入；若返回 0 说明遇到 EOF（如 Ctrl+D 或管道结束） */
        if (!read_user_input(raw_input, sizeof(raw_input), &choice)) {
            printf("\n检测到输入结束 (EOF)，程序退出。\n");
            break;
        }

        /* 4. 分发执行对应系统查询/退出操作，并将显示内容同步记录到 log.txt */
        handle_menu_choice(raw_input, choice, &running);
    }

    /* 正常返回操作系统退出码 0 */
    return 0;
}
```

### 3.9.8 `src/menu.c`

```c
/**
 * @file menu.c
 * @brief 命令行交互菜单渲染、用户输入清洗与功能分发模块实现
 *
 * 本模块是整个程序的交互调度中枢，主要职责包括：
 *   1. 按题目规范排版输出命令行菜单；
 *   2. 安全读取整行用户输入，去除首尾空白并实现大小写不敏感匹配；
 *   3. 根据选项 A~F 调度 sysinfo 模块采集信息或结束循环，并兜底处理非法输入；
 *   4. 将同一份输出缓冲区同时展示给终端用户和写入 log.txt，确保屏显与日志严格一致。
 */

#include "menu.h"    /* 本模块对外声明的菜单接口 */
#include "common.h"  /* 引入 INFO_BUF_SIZE、INPUT_BUF_SIZE 常量 */
#include "logger.h"  /* 引入 log_interaction 日志写入接口 */
#include "sysinfo.h" /* 引入 A~E 五项系统信息查询接口 */

#include <ctype.h>   /* 引入 isspace、toupper 字符判断与大小写转换函数 */
#include <stdio.h>   /* 引入 printf、fgets、snprintf、stdin 标准 I/O 接口 */
#include <string.h>  /* 引入 strlen 字符串长度计算函数 */

/**
 * @brief 打印命令行交互主菜单
 *
 * 菜单标题与 A~F 各功能项严格按照实验题目要求的格式排版输出。
 */
void print_menu(void) {
    printf("-------------------\n");
    printf("C         交互菜单\n");
    printf("-------------------\n");
    printf("A:查看CPU硬件信息\n");
    printf("B:查看进程运行信息\n");
    printf("C:查看内存硬件信息、内存使用信息\n");
    printf("D:查看存储设备硬件信息、存储设备使用信息\n");
    printf("E:查看系统版本信息\n");
    printf("F:退出\n");
    printf("-------------------\n");
}

/**
 * @brief 整行读取用户输入，并进行首尾空白裁剪与单字符大写归一化
 *
 * 设计要点：
 *   - 使用 fgets() 而非 scanf("%c")，避免输入缓冲区中残留 '\n' 导致下一次读取被直接跳过；
 *   - 将字符强制转换为 unsigned char 后再传入 isspace()/toupper()，避免中文或负值 char
 *     在部分平台上触发未定义行为；
 *   - 仅当裁剪空白后恰好剩 1 个字符时才视为候选选项，防止 "AB" 这类多字符输入被误判为 'A'。
 *
 * @param raw_buf           输出参数，保存裁剪首尾空白后的用户原始输入字符串
 * @param buf_size          raw_buf 缓冲区总容量（字节数）
 * @param normalized_choice 输出参数，保存归一化后的单字符选项（'A'~'Z' 等，非法长度时为 '?'）
 * @return int              成功读入一行返回 1；到达 EOF 或读取异常返回 0
 */
int read_user_input(char *raw_buf, size_t buf_size, char *normalized_choice) {
    /* 临时行缓冲区，用于接收标准输入的一整行内容（包含末尾换行符） */
    char line[INPUT_BUF_SIZE];

    /* 从 stdin 读取一行；返回 NULL 表示到达文件末尾（EOF）或发生读取错误 */
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }

    /* 跳过字符串开头的所有空白字符（空格、制表符、回车、换行等） */
    char *start = line;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }

    /* 从末尾反向裁剪所有尾随空白字符（包括 fgets 保留的 '\n' 和 Windows 下的 '\r'） */
    size_t len = strlen(start);
    while (len > 0 && isspace((unsigned char)start[len - 1])) {
        start[--len] = '\0';
    }

    /* 安全拷贝清洗后的原始输入到调用方缓冲区，便于后续日志记录与错误提示 */
    snprintf(raw_buf, buf_size, "%s", start);

    /* 仅当有效输入为单个字符时转为大写（实现 a/A 等大小写兼容）；否则标记为非法 '?' */
    if (len == 1) {
        *normalized_choice = (char)toupper((unsigned char)start[0]);
    } else {
        *normalized_choice = '?';
    }
    return 1;
}

/**
 * @brief 分发处理用户选择的菜单项，打印查询结果并追加写入日志
 *
 * 所有选项的输出均先汇聚到局部缓冲区 output_buf 中，再统一执行一次 printf()
 * 和一次 log_interaction()，既避免了重复采集，也保证了屏幕内容与 log.txt 完全一致。
 *
 * @param raw_input 用户清洗后的原始输入字符串
 * @param choice    经 read_user_input() 标准化后的单字符选项
 * @param running   指向主循环控制标志的指针（选择 'F' 时修改为 0 以结束程序）
 * @return int      返回 log_interaction() 的状态码（0 表示成功，-1 表示写日志失败）
 */
int handle_menu_choice(const char *raw_input, char choice, int *running) {
    /* 统一结果缓冲区：用于承载本次查询或提示的全部文本内容 */
    char output_buf[INFO_BUF_SIZE];
    output_buf[0] = '\0'; /* 初始化为空字符串，供后续 append_text() 安全拼接 */

    /* 记录本次操作对应的中文功能描述，默认归类为“无效选项” */
    const char *action_name = "无效选项";

    /* 根据标准化后的大写选项字母分发至对应业务处理分支 */
    switch (choice) {
        case 'A':
            action_name = "查看CPU硬件信息";
            query_cpu_info(output_buf, sizeof(output_buf));
            break;
        case 'B':
            action_name = "查看进程运行信息";
            query_process_info(output_buf, sizeof(output_buf));
            break;
        case 'C':
            action_name = "查看内存硬件信息、内存使用信息";
            query_memory_info(output_buf, sizeof(output_buf));
            break;
        case 'D':
            action_name = "查看存储设备硬件信息、存储设备使用信息";
            query_storage_info(output_buf, sizeof(output_buf));
            break;
        case 'E':
            action_name = "查看系统版本信息";
            query_system_version(output_buf, sizeof(output_buf));
            break;
        case 'F':
            action_name = "退出";
            snprintf(output_buf, sizeof(output_buf), "已退出系统信息交互菜单，再见！\n");
            /* 安全检查指针非空后，通知 main() 中的 while 循环正常退出 */
            if (running != NULL) {
                *running = 0;
            }
            break;
        default:
            /* 兜底处理：涵盖空输入、多字符输入或非 A~F 字母等所有非法情况 */
            action_name = "无效选项";
            snprintf(
                output_buf,
                sizeof(output_buf),
                "无效的输入选项 \"%s\"，请输入 A-F 之间的选项。\n",
                (raw_input != NULL && raw_input[0] != '\0') ? raw_input : "<空输入>"
            );
            break;
    }

    /* 将完整结果打印至终端屏幕（前后各空一行增强可读性） */
    printf("\n%s\n", output_buf);

    /* 将本次输入、功能名与完整屏幕输出同步写入 log.txt */
    return log_interaction(raw_input, action_name, output_buf);
}
```

### 3.9.9 `src/sysinfo.c`

```c
/**
 * @file sysinfo.c
 * @brief Linux 系统硬件信息与运行状态采集模块实现
 *
 * 本模块对应交互菜单的 A~E 五大核心查询功能：
 *   - A: CPU 硬件架构、核数、型号、虚拟化与各级缓存（lscpu）
 *   - B: 系统总进程数及按 CPU 占用率降序排列的 Top 15 进程（ps）
 *   - C: 内存硬件摘要（lsmem）+ 内存使用概览（free -h）+ /proc/meminfo 关键指标
 *   - D: 存储设备拓扑与物理硬件标识（lsblk + /sys/block）+ 磁盘空间占用（df -hT）
 *   - E: 内核与主机信息（uname -a）+ 发行版信息（/etc/os-release）+ 内核编译信息（/proc/version）
 *
 * 所有采集方案均可在普通非 root 用户权限下正常运行，并将结果安全写入调用方缓冲区。
 */

#define _POSIX_C_SOURCE 200809L /* 启用 POSIX.1-2008 标准特性（确保 dirent、popen 等接口声明可见） */

#include "sysinfo.h"  /* 本模块对外暴露的五项查询接口声明 */
#include "cmd_util.h" /* 引入 append_text、run_command_append、read_first_line 工具函数 */
#include "common.h"   /* 引入项目公共常量定义 */

#include <dirent.h>   /* 引入 opendir、readdir、closedir 用于遍历 /sys/block 目录 */
#include <stdio.h>    /* 引入 snprintf 格式化路径字符串 */
#include <string.h>   /* 引入 strlen 计算字符串长度 */

/**
 * @brief 选项 A：采集 CPU 硬件信息
 *
 * 调用 lscpu 获取详尽的处理器硬件属性，并通过 grep -Ev 过滤掉冗长的指令集标志位
 * （Flags:）与安全漏洞缓解状态（Vulnerability ），保留架构、位宽、核心/线程拓扑、
 * 型号名称、虚拟化支持及 L1/L2/L3 缓存等最核心的信息，兼顾信息完整度与可读性。
 *
 * @param buf      输出缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；参数无效返回 -1
 */
int query_cpu_info(char *buf, size_t buf_size) {
    /* 防御性参数校验，防止空指针解引用或零长度写入 */
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    /* 清空缓冲区起始位置，确保本次查询从头拼接 */
    buf[0] = '\0';

    append_text(buf, buf_size, "[CPU 硬件信息]\n");
    run_command_append(
        "lscpu 2>/dev/null | grep -Ev '^(Flags:|Vulnerability )'",
        buf,
        buf_size
    );
    return 0;
}

/**
 * @brief 选项 B：采集系统进程运行信息
 *
 * 分两部分采集：
 *   1. 通过 `ps -e --no-headers | wc -l` 统计当前系统全部运行/休眠进程总数；
 *   2. 通过 `ps -eo pid,ppid,user,%cpu,%mem,stat,comm --sort=-%cpu | head -n 16`
 *      列出表头（1 行）及按 CPU 使用率降序排列的前 15 个进程，避免全量进程刷屏。
 *
 * @param buf      输出缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；参数无效返回 -1
 */
int query_process_info(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    buf[0] = '\0';

    append_text(buf, buf_size, "[进程运行信息]\n");

    /* 先单独捕获系统进程总数，再去除命令输出末尾附带的换行符/回车符 */
    char count_buf[64] = "";
    run_command_append("ps -e --no-headers | wc -l", count_buf, sizeof(count_buf));
    size_t len = strlen(count_buf);
    while (len > 0 && (count_buf[len - 1] == '\n' || count_buf[len - 1] == '\r')) {
        count_buf[--len] = '\0';
    }

    /* 拼接进程总数与 Top 15 高 CPU 占用进程明细表 */
    append_text(buf, buf_size, "当前系统进程总数: %s\n", count_buf);
    append_text(buf, buf_size, "按 CPU 占用排序的前 15 个进程:\n");
    run_command_append(
        "ps -eo pid,ppid,user,%cpu,%mem,stat,comm --sort=-%cpu | head -n 16",
        buf,
        buf_size
    );
    return 0;
}

/**
 * @brief 选项 C：采集内存硬件信息与内存使用信息
 *
 * 结合三种互补数据源，兼顾硬件规格与实时内存消耗：
 *   1. `lsmem --summary`：无需 root 权限即可查看内存块大小与在线/离线总物理内存；
 *   2. `free -h`：以人类可读单位（Gi/Mi）展示物理内存与 Swap 的总量、已用、空闲与缓存；
 *   3. `/proc/meminfo`：直接提取内核导出的精确 kB 级关键内存统计字段。
 *
 * @param buf      输出缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；参数无效返回 -1
 */
int query_memory_info(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    buf[0] = '\0';

    /* 1. 内存硬件摘要信息 */
    append_text(buf, buf_size, "[内存硬件信息 (lsmem)]\n");
    run_command_append("lsmem --summary 2>/dev/null", buf, buf_size);

    /* 2. 人类可读的内存与交换分区使用概况 */
    append_text(buf, buf_size, "\n[内存使用信息 (free -h)]\n");
    run_command_append("free -h", buf, buf_size);

    /* 3. 内核虚拟文件 /proc/meminfo 中的精确核心指标 */
    append_text(buf, buf_size, "\n[核心内存指标 (/proc/meminfo)]\n");
    run_command_append(
        "grep -E '^(MemTotal|MemFree|MemAvailable|Buffers|Cached|SwapTotal|SwapFree):' /proc/meminfo",
        buf,
        buf_size
    );
    return 0;
}

/**
 * @brief 内部辅助函数：扫描 /sys/block 目录补充块设备硬件型号/名称标识
 *
 * 遍历 Linux sysfs 中的 /sys/block 下的每个块设备子目录，依次尝试读取：
 *   - /sys/block/<dev>/device/model（SCSI/SATA/NVMe 等物理磁盘型号）
 *   - /sys/block/<dev>/device/name （部分虚拟化或嵌入式块设备名称）
 * 若至少发现一个有效硬件标识，则自动追加标题与逐条型号信息到结果缓冲区中。
 *
 * @param buf      输出缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 */
static void append_block_hw_models(char *buf, size_t buf_size) {
    /* 打开内核 sysfs 块设备目录，若当前环境无该目录或无权限则静默返回 */
    DIR *dir = opendir("/sys/block");
    if (dir == NULL) {
        return;
    }

    int found = 0;         /* 标记是否已打印区块标题，避免无任何设备型号时输出空标题 */
    struct dirent *entry;  /* 目录项迭代指针 */

    while ((entry = readdir(dir)) != NULL) {
        /* 跳过当前目录 "."、上级目录 ".." 以及其他隐藏条目 */
        if (entry->d_name[0] == '.') {
            continue;
        }

        char model_path[320]; /* 构造 sysfs 属性文件完整路径 */
        char model_val[128];  /* 存放读取到的设备型号或名称字符串 */

        /* 优先尝试读取 device/model；若不存在或为空，则回退尝试 device/name */
        snprintf(model_path, sizeof(model_path), "/sys/block/%s/device/model", entry->d_name);
        if (read_first_line(model_path, model_val, sizeof(model_val)) != 0) {
            snprintf(model_path, sizeof(model_path), "/sys/block/%s/device/name", entry->d_name);
            if (read_first_line(model_path, model_val, sizeof(model_val)) != 0) {
                /* 虚拟盘（如 loop、ram 等）通常无上述硬件属性文件，直接跳过 */
                continue;
            }
        }

        /* 首次命中有效硬件型号时追加小节标题 */
        if (!found) {
            append_text(buf, buf_size, "\n[块设备硬件标识 (/sys/block)]\n");
            found = 1;
        }
        append_text(buf, buf_size, "  %-12s 型号/标识: %s\n", entry->d_name, model_val);
    }

    /* 释放目录流句柄，防止文件描述符泄漏 */
    closedir(dir);
}

/**
 * @brief 选项 D：采集存储设备硬件信息与存储空间使用信息
 *
 * 分两部分展示：
 *   1. 存储设备硬件信息：使用 `lsblk -o NAME,SIZE,TYPE,TRAN,ROTA,MODEL` 查看块设备
 *      层级、容量、类型、传输总线、是否机械盘及型号，并由 append_block_hw_models() 补充 sysfs 型号；
 *   2. 存储设备使用信息：使用 `df -hT` 排除伪文件系统（tmpfs/devtmpfs/squashfs），
 *      并通过 awk `!seen[$1]++` 按设备名去重，清晰呈现真实磁盘分区容量与使用率。
 *
 * @param buf      输出缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；参数无效返回 -1
 */
int query_storage_info(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    buf[0] = '\0';

    /* 1. 块设备拓扑与硬件型号信息 */
    append_text(buf, buf_size, "[存储设备硬件信息 (lsblk)]\n");
    run_command_append("lsblk -o NAME,SIZE,TYPE,TRAN,ROTA,MODEL", buf, buf_size);
    append_block_hw_models(buf, buf_size);

    /* 2. 真实挂载分区的空间使用率信息 */
    append_text(buf, buf_size, "\n[存储设备使用信息 (df -hT)]\n");
    run_command_append(
        "df -hT -x tmpfs -x devtmpfs -x squashfs 2>/dev/null | awk 'NR==1 || !seen[$1]++'",
        buf,
        buf_size
    );
    return 0;
}

/**
 * @brief 选项 E：采集操作系统发行版与内核版本信息
 *
 * 组合三个权威来源输出系统版本全貌：
 *   1. `uname -a`：内核名称、主机名、内核发行号、构建时间与 CPU 架构；
 *   2. `/etc/os-release`：筛选标准发行版标识字段（如 openEuler 22.03 LTS）；
 *   3. `/proc/version`：直接读取内核编译时的 GCC/Binutils 工具链与构建主机信息。
 *
 * @param buf      输出缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；参数无效返回 -1
 */
int query_system_version(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    buf[0] = '\0';

    /* 1. 内核运行版本与主机体系结构 */
    append_text(buf, buf_size, "[内核与主机信息 (uname -a)]\n");
    run_command_append("uname -a", buf, buf_size);

    /* 2. Linux 发行版标准化版本描述 */
    append_text(buf, buf_size, "\n[操作系统发行版 (/etc/os-release)]\n");
    run_command_append(
        "grep -E '^(NAME|PRETTY_NAME|ID|VERSION|BUILD_ID)=' /etc/os-release 2>/dev/null",
        buf,
        buf_size
    );

    /* 3. 内核编译环境及版本详情 */
    char proc_ver[512];
    if (read_first_line("/proc/version", proc_ver, sizeof(proc_ver)) == 0) {
        append_text(buf, buf_size, "\n[内核编译版本 (/proc/version)]\n%s\n", proc_ver);
    }
    return 0;
}
```

### 3.9.10 `src/logger.c`

```c
/**
 * @file logger.c
 * @brief 交互日志持久化记录模块实现
 *
 * 本模块负责满足实验要求“将用户输入选项、执行时间与显示信息写入 log.txt”：
 *   - 以追加模式（"a"）打开日志文件，保留多次运行的全部历史记录；
 *   - 使用线程安全的 POSIX 函数 localtime_r() 与 strftime() 生成精确到秒的本地时间戳；
 *   - 按结构化分隔块格式写入执行时间、用户输入、功能名及完整屏幕显示文本。
 */

#define _POSIX_C_SOURCE 200809L /* 启用 POSIX.1-2008 特性，确保 localtime_r() 函数声明可用 */

#include "logger.h" /* 本模块对外暴露的日志记录接口 */
#include "common.h" /* 引入日志文件默认路径宏 LOG_FILE_PATH ("log.txt") */

#include <stdio.h>  /* 引入 fopen、fprintf、fclose、perror 标准文件 I/O 函数 */
#include <string.h> /* 引入 strlen 用于检测输出末尾是否已带换行符 */
#include <time.h>   /* 引入 time、localtime_r、strftime、struct tm 时间处理接口 */

/**
 * @brief 将单次菜单交互的时间、选项与完整显示信息追加写入 log.txt
 *
 * 每次调用独立完成“打开 -> 格式化写入 -> 关闭”流程，保证即便程序后续意外中断，
 * 已发生的交互日志也已即时刷盘保存，不会丢失在用户态缓冲区中。
 *
 * @param raw_input      用户清洗后的原始输入字符串（为空或 NULL 时记录为 "<空输入>"）
 * @param action_name    操作对应的中文功能说明（为 NULL 时记录为 "未知操作"）
 * @param display_output 终端实际展示的完整输出内容（为 NULL 时记录为空串）
 * @return int           日志写入成功返回 0；打开日志文件失败返回 -1
 */
int log_interaction(const char *raw_input, const char *action_name, const char *display_output) {
    /* 以追加模式打开 log.txt（文件不存在时自动创建，已存在时写入到文件末尾） */
    FILE *fp = fopen(LOG_FILE_PATH, "a");
    if (fp == NULL) {
        perror("打开日志文件失败");
        return -1;
    }

    /* 获取当前 Unix 时间戳，并通过线程安全的 localtime_r() 转换为本地日历时间 */
    time_t now = time(NULL);
    struct tm tm_info;
    char time_buf[64] = "unknown"; /* 时间转换异常时的安全默认值 */
    if (localtime_r(&now, &tm_info) != NULL) {
        /* 按 "YYYY-MM-DD HH:MM:SS" 精确到秒格式化执行时间 */
        strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", &tm_info);
    }

    /* 对输入参数进行空指针/空字符串兜底保护，防止 fprintf 出现未定义行为 */
    const char *input_str = (raw_input != NULL && raw_input[0] != '\0') ? raw_input : "<空输入>";
    const char *action_str = (action_name != NULL) ? action_name : "未知操作";
    const char *output_str = (display_output != NULL) ? display_output : "";

    /* 按清晰统一的块格式写入本次交互的完整记录 */
    fprintf(fp, "============================================================\n");
    fprintf(fp, "执行时间: %s\n", time_buf);
    fprintf(fp, "用户输入选项: %s (%s)\n", input_str, action_str);
    fprintf(fp, "显示信息:\n%s", output_str);

    /* 若显示内容为空或末尾不以换行符结尾，则补写一个换行符，避免底部分隔线黏连在同行 */
    size_t len = strlen(output_str);
    if (len == 0 || output_str[len - 1] != '\n') {
        fprintf(fp, "\n");
    }
    fprintf(fp, "============================================================\n\n");

    /* 及时关闭文件流，触发内核缓冲刷新并释放文件描述符 */
    fclose(fp);
    return 0;
}
```

### 3.9.11 `src/cmd_util.c`

```c
/**
 * @file cmd_util.c
 * @brief 底层文本安全拼接、外部命令输出捕获与单行内核文件读取工具实现
 *
 * 本模块为上层 sysinfo 模块提供三项基础能力：
 *   1. append_text()        : 基于 vsnprintf() 的定长缓冲区防溢出格式化拼接；
 *   2. run_command_append() : 基于 popen()/fgets()/pclose() 的命令标准输出捕获；
 *   3. read_first_line()    : 基于 fopen()/fgets() 的轻量化单行文件读取与去空白。
 */

#define _POSIX_C_SOURCE 200809L /* 启用 POSIX.1-2008 标准，确保 popen() 与 pclose() 声明可见 */

#include "cmd_util.h" /* 本模块对外暴露的工具函数声明 */

#include <stdarg.h>   /* 引入 va_list、va_start、va_end 支持可变参数格式化 */
#include <stdio.h>    /* 引入 vsnprintf、popen、pclose、fopen、fgets、fclose */
#include <string.h>   /* 引入 strlen 计算缓冲区当前已用字节数 */

/**
 * @brief 向定长字符串缓冲区末尾安全地追加格式化文本
 *
 * 实现原理：先用 strlen(buf) 定位当前字符串结束符 '\0' 的偏移量 used，
 * 再将剩余可用空间 (buf_size - used) 传给 vsnprintf()，确保无论格式化结果多长
 * 都不会越界写入，且目标缓冲区始终以 '\0' 正确终止。
 *
 * @param buf      目标字符串缓冲区（调用前需保证内容合法且以 '\0' 结尾）
 * @param buf_size 目标缓冲区总容量（字节数）
 * @param fmt      printf 风格的格式控制字符串
 * @param ...      对应格式占位符的可变参数
 * @return int     追加成功返回 0；参数无效、缓冲区已无剩余空间或格式化出错返回 -1
 */
int append_text(char *buf, size_t buf_size, const char *fmt, ...) {
    /* 参数合法性检查 */
    if (buf == NULL || buf_size == 0 || fmt == NULL) {
        return -1;
    }

    /* 检查缓冲区是否已满（至少需要保留 1 字节存放结束符 '\0'） */
    size_t used = strlen(buf);
    if (used >= buf_size - 1) {
        return -1;
    }

    /* 使用可变参数列表向 buf + used 位置安全格式化写入 */
    va_list args;
    va_start(args, fmt);
    int written = vsnprintf(buf + used, buf_size - used, fmt, args);
    va_end(args);

    /* vsnprintf 返回负值表示编码或格式化错误 */
    if (written < 0) {
        return -1;
    }
    return 0;
}

/**
 * @brief 通过只读管道执行 Linux Shell 命令，并将其标准输出逐行追加至缓冲区
 *
 * 相比 system() 直接输出到终端，使用 popen(cmd, "r") 可以将外部命令（如 lscpu、
 * ps、free、lsblk、df 等）的输出捕获到内存缓冲区，从而供终端显示与 log.txt 写入共享。
 *
 * @param cmd      待执行的 Shell 命令字符串
 * @param buf      接收输出文本的目标缓冲区
 * @param buf_size 目标缓冲区总容量（字节数）
 * @return int     命令管道正常完成返回 0；参数无效、popen 失败或 pclose 异常返回 -1
 */
int run_command_append(const char *cmd, char *buf, size_t buf_size) {
    if (cmd == NULL || buf == NULL || buf_size == 0) {
        return -1;
    }

    /* 启动子 Shell 执行命令并建立读取其标准输出的管道 */
    FILE *fp = popen(cmd, "r");
    if (fp == NULL) {
        append_text(buf, buf_size, "[错误] 无法执行命令: %s\n", cmd);
        return -1;
    }

    /* 按行循环读取命令输出并安全拼接到目标缓冲区；若缓冲区写满则提前跳出循环 */
    char line[512];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (append_text(buf, buf_size, "%s", line) != 0) {
            break;
        }
    }

    /* 关闭管道并回收子进程退出状态，避免产生僵尸进程 */
    int status = pclose(fp);
    return (status == -1) ? -1 : 0;
}

/**
 * @brief 读取指定文本文件的第一行内容，并裁剪末尾换行符、回车符及尾随空格
 *
 * 主要用于读取 Linux /proc 与 /sys 内核虚拟文件（例如 /proc/version、
 * /sys/block/<dev>/device/model），这类文件末尾常带有 '\n' 或补齐空格。
 *
 * @param path     待读取的文件路径
 * @param out      存放读取结果的缓冲区
 * @param out_size 输出缓冲区总容量（字节数）
 * @return int     成功读取到非空文本返回 0；打开失败、读到空行或参数非法返回 -1
 */
int read_first_line(const char *path, char *out, size_t out_size) {
    if (path == NULL || out == NULL || out_size == 0) {
        return -1;
    }

    /* 以只读文本模式打开目标文件 */
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        return -1;
    }

    /* 仅读取文件的第一行内容，读取完毕后立即关闭文件释放句柄 */
    if (fgets(out, (int)out_size, fp) == NULL) {
        fclose(fp);
        return -1;
    }
    fclose(fp);

    /* 去除字符串末尾的 '\n'、'\r' 以及 sysfs 型号字段常见的尾随空格 */
    size_t len = strlen(out);
    while (len > 0 && (out[len - 1] == '\n' || out[len - 1] == '\r' || out[len - 1] == ' ')) {
        out[--len] = '\0';
    }

    /* 仅当裁剪后仍包含有效内容时返回成功（0），否则返回 -1 */
    return (len > 0) ? 0 : -1;
}
```

---

# 附加题：Linux 网络监控 Shell 脚本

## 4.1 实验环境说明

本实验的前端交互程序 `netmon.sh` 与后台采集守护程序 `netmond.sh` 均部署并运行于远端 Linux 云主机环境，具体软硬件运行环境声明如下：

| 环境项目 | 详细信息 |
| :--- | :--- |
| **远端操作系统** | **openEuler 22.03 LTS** |
| **内核版本** | `Linux hcss-ecs-bfbd 5.10.0-60.139.0.166.oe2203.x86_64 #1 SMP Thu May 30 05:17:57 UTC 2024 x86_64 GNU/Linux` |
| **主机名 / 用户** | `hcss-ecs-bfbd` / `lin` |
| **Shell 版本** | `GNU bash, version 5.1.9(1)-release (x86_64-openEuler-linux-gnu)` |
| **主出口网卡** | `eth0`（状态 `up`，默认路由 `default via 172.31.0.1 dev eth0`） |
| **程序部署路径** | `/home/lin/fin-4`（`netmon.sh`、`netmond.sh`、持久化数据 `data/daily.csv`） |
| **运行内存快照** | `/dev/shm/netmon_1000/live.env`（基于内存文件系统 `tmpfs`） |
| **主要系统工具** | `ss`（`iproute2`）、`ip`、`awk`、`flock`、`sort`、`uniq` |

> **说明**：本次实验的全部运行结果与终端截图均直接采集自上述远端 **openEuler 22.03 LTS** 主机上的真实运行会话。

---

## 4.2 实验要求回顾

根据实验题目要求，需设计一个交互式 Linux Shell 脚本程序，运行主界面格式如下：

```text
--------------------
Linux      实时时间（精确到秒）
--------------------
A:实时上传、下载速率显示
B:每日上传、下载流量统计
C:Top5远程TCP端口连接数统计
D:退出
--------------------
```

具体功能与报告要求：
1. 第一行（菜单标题栏）显示实时时间，且精确到秒；
2. 当用户输入相应字母（`A` / `B` / `C` / `D`）时执行对应功能；
3. 实验报告需包含完整的设计思路与各项功能的运行结果。

---

## 4.3 设计思路与系统架构

### 4.3.1 前后端分离架构设计

如果采用单个 Shell 脚本在前台临时采样，则仅在用户停留在菜单页面期间才能累计流量，一旦退出前端便会丢失当日流量统计。为此，本程序采用**前后端分离架构**，将“持续数据采集与持久化”和“终端交互展示”解耦为两个脚本协同工作：

```text
+-------------------------------------------------------------------------+
|                 远端主机 (openEuler 22.03 LTS / eth0)                    |
|                                                                         |
|  /sys/class/net/eth0/statistics/{rx,tx}_bytes   (内核网络收发字节计数)    |
|                     |                                                   |
|                     | 每 1 秒读取一次                                    |
|                     v                                                   |
|           [ 后端守护进程 netmond.sh ]  (nohup 后台常驻 + flock 单实例锁)  |
|                |                   |                                    |
|   每 1 秒原子写入|                   | 每 30 秒 / 00:00 跨日 / 退出时落盘  |
|                v                   v                                    |
|   /dev/shm/netmon_1000/live.env    /home/lin/fin-4/data/daily.csv       |
|         (内存实时快照)                    (按日持久化历史存档)             |
|                \                   /                                    |
|                 v                 v                                     |
|           [ 前端交互程序 netmon.sh ]  <---- ss -ntH state established   |
|                - 实时秒级时钟主菜单          (/proc/net/tcp{,6} 兜底)    |
|                - A: 实时速率  B: 每日流量  C: Top5 端口  D: 退出         |
+-------------------------------------------------------------------------+
```

| 组件 | 脚本文件 | 核心职责 |
| :--- | :--- | :--- |
| **后端采集守护进程** | `netmond.sh` | 自动识别主出口网卡；每 1s 读取 sysfs 计数并计算实时速率与当日累计；每 1s 原子写入内存快照 `live.env`；每 30s、跨自然日及退出时原子落盘 `data/daily.csv`；支持 `start` / `stop` / `status` / `run` 子命令。 |
| **前端交互菜单程序** | `netmon.sh` | 启动时自动检测并拉起后端守护进程；绘制符合题目格式的实时时钟主菜单；响应 `A/B/C/D` 单键输入并展示对应监控视图；退出时保持后端常驻不中断每日累计。 |

---

### 4.3.2 后端采集守护进程 (`netmond.sh`) 核心设计

1. **主出口网卡自动识别（`detect_primary_iface`）**  
   支持通过 `--iface <网卡名>` 手动指定网卡；未指定时按四级策略自动探测：
   - 优先解析 `ip route show default` 提取默认路由出口设备（本机自动识别为 `eth0`）；
   - 若无 `ip` 命令，回退解析内核路由表 `/proc/net/route` 中目的地址为 `00000000` 的接口；
   - 继续回退扫描 `/sys/class/net/*` 中首个 `operstate` 为 `up` 的非回环（非 `lo`）网卡；
   - 最终兜底选取首个非 `lo` 网卡，并通过 `validate_iface` 校验 `rx_bytes` 与 `tx_bytes` 可读性。

2. **单实例互斥与优雅启停机制**  
   - **文件锁防重复启动**：`run_collector` 通过 `exec 9>"$LOCK_FILE"` 配合 `flock -n 9` 确保同用户下仅运行一个采集实例。
   - **进程存活精确判定（`get_running_pid` / `is_pid_alive`）**：不仅检查 PID 文件和 `kill -0`，还进一步核验 `/proc/<pid>/status` 排除僵尸进程（`State: Z`），并核验 `/proc/<pid>/cmdline` 包含 `netmond.sh`，防止 PID 复用误判。
   - **信号处理与退出强制落盘**：启动时使用 `nohup "$0" run ... </dev/null &` 脱离控制终端，内部注册 `trap '' HUP` 忽略终端关闭信号；注册 `trap handle_stop_signal TERM INT`，收到停止信号时立即终止后台 `sleep` 子进程并调用 `flush_daily_csv` 将内存中尚未落盘的最后一段累计值写入 `daily.csv`，避免数据丢失。

3. **高精度速率计算与跨日归档（`run_collector`）**  
   - 每 1 秒读取 `/sys/class/net/<iface>/statistics/{rx,tx}_bytes`，同时利用 Bash 5 内置高精度变量 `EPOCHREALTIME`（兜底 `date '+%s.%N'`）记录两次采样的真实时间差 $\Delta t$，通过 `awk` 计算精确速率：
     $$\text{RX\_BPS} = \frac{\Delta \text{rx\_bytes}}{\Delta t}, \quad \text{TX\_BPS} = \frac{\Delta \text{tx\_bytes}}{\Delta t}$$
   - 兼容网卡重置或内核计数器回绕：当 `curr < prev` 时取增量 `delta = curr`。
   - **断点续计与跨日切换**：启动时通过 `load_today_from_csv` 载入 `daily.csv` 中当日已有累计值并从当前内核计数基线起增量累加；运行中检测到日期变化（`00:00` 跨日）时，先将前一日最终流量落盘，再将新一天累计重置为当次增量并立即建档。

4. **双层原子写入策略**  
   - **内存快照（热数据）**：每秒先写入 `${LIVE_FILE}.tmp.$$` 再执行 `mv -f` 原子替换 `/dev/shm/netmon_<uid>/live.env`。由于位于 `tmpfs` 内存文件系统，无磁盘 I/O 开销，且原子重命名保证前端读取时不会出现内容截断。
   - **CSV 存档（冷数据）**：每 30 秒通过 `flush_daily_csv` 生成临时文件 `${DAILY_CSV}.tmp.$$` 后 `mv -f` 原子覆盖 `data/daily.csv`，格式为标准 CSV：`date,iface,rx_bytes,tx_bytes`。

---

### 4.3.3 前端交互程序 (`netmon.sh`) 核心设计

1. **后端自愈与安全快照读取**  
   - 启动前端前调用 `ensure_daemon_running` 检查守护进程存活及快照文件可读性，若未运行则自动拉起 `netmond.sh start`。
   - 读取 `live.env` 时不直接执行 `source`，而是通过 `read_live_snapshot` 逐行以 `IFS='=' read -r key val` 配合 `case` 白名单赋值给指定变量，杜绝异常文件内容引发的任意代码执行风险。

2. **要求 (1) 实现：主菜单实时秒级时钟（原地无闪烁刷新）**  
   - 使用 Bash 内置格式化语法 `printf -v now_str '%(%Y-%m-%d %H:%M:%S)T' -1` 获取系统时间，无需每秒 `fork/exec` 外部 `date` 进程，开销极低。
   - 主循环 `run_tty_loop` 使用 `IFS= read -r -t 1 -n 1 -s key` 实现 1 秒超时非阻塞单键监听：当 1 秒内无按键输入（`read` 返回码 `> 128`）时，调用 `refresh_menu_clock` 输出 ANSI 转义控制序列：
     ```bash
     printf '\033[?25l\033[s\033[2;12H%s\033[K\033[u\033[?25h' "$now_str"
     ```
     该序列依次执行“隐藏光标 → 保存当前光标位置 → 跳转至第 2 行第 12 列（`Linux      ` 之后）→ 覆写最新时间并清除行尾 → 恢复光标到输入提示处 → 显示光标”，实现真正的每秒原地跳动刷新，不产生整屏闪烁，也不干扰用户输入。

3. **要求 (2) 实现：单键分发与健壮性处理**  
   - 通过 `${key^^}` 统一转为大写，同时支持大小写 `a/b/c/d` 与 `A/B/C/D`，无需按回车即可即时进入子视图。
   - 捕获 `\x1b` 开头的方向键等功能键转义序列并丢弃后续字节，避免方向键中的字符（如 `\x1b[A` 中的 `A`）误触发菜单选项。
   - 输入非法字符时，在输入框下方原地输出 `提示: 无效选项 '...'，请按 A-D 选择功能。` 并恢复光标位置，保持主菜单版面整洁。
   - 检测到非 TTY 环境（如管道或脚本自动化测试）时，自动切换至 `run_non_tty_loop` 按行读取输入并输出单帧结果。

4. **四大功能模块详细设计**  
   - **功能 A（实时上传、下载速率显示，`view_realtime_rate`）**：  
     每秒轮询内存快照 `live.env` 并使用 `\033[H` 原地重绘，同时记录当前会话内的峰值速率（`peak_rx`、`peak_tx`）。`format_rate_row` 自动完成 `B/s → KB/s → MB/s → GB/s` 单位自适应换算与 `Mbps` 带宽换算（$\text{Mbps} = \frac{\text{bps} \times 8}{10^6}$），并按对数刻度将约 `100 B/s` 至 `100 MB/s` 映射为 24 格 ASCII 进度条，既能清晰反映几 KB/s 的轻量交互流量，也能直观呈现数 MB/s 的下载带宽；底部同步展示当日实时累计上传/下载字节数。按 `q` 或 `Ctrl+C` 返回主菜单。
   - **功能 B（每日上传、下载流量统计，`view_daily_traffic`）**：  
     调用 `render_daily_table` 将磁盘历史存档 `data/daily.csv` 与内存中最新当日统计值按 `(date, iface)` 键合并——当日条目直接以内存实时值覆盖磁盘快照，消除 30 秒落盘延迟。所有记录按日期升序排序，历史日期标注 `[已存档]`，当前监测日期标注 `[实时累计]`；当记录多于 1 天时自动计算并展示跨日 `累计合计` 行，界面每秒自动刷新。
   - **功能 C（Top5 远程 TCP 端口连接数统计，`view_top5_tcp_ports`）**：  
     `collect_remote_tcp_ports` 优先执行 `ss -ntH state established` 仅过滤已建立（`ESTABLISHED`）的 TCP 连接，通过 `awk` 从最后一列（对端地址 `Peer Address:Port`）去除最后一个冒号及之前内容（同时兼容 IPv4 与 `[IPv6]:port` 格式）提取纯数字远程端口；若系统未安装 `ss`，则自动降级解析 `/proc/net/tcp` 与 `/proc/net/tcp6` 中状态字段为 `01` 的条目并将十六进制端口号转为十进制。随后经管道：
     ```bash
     sort | uniq -c | sort -k1,1nr -k2,2n | head -n 5
     ```
     完成频次统计、按连接数降序（同连接数按端口号升序）排序并截取前 5 名。展示阶段读取 `/etc/services` 将端口号映射为常见 TCP 服务名（未收录显示 `-`），计算各端口在全部 `ESTABLISHED` 连接中的占比并绘制 20 格分布条，支持按 `r` 立即手动刷新。
   - **功能 D（安全退出，`print_exit_summary`）**：  
     置位 `MAIN_STOP=1` 跳出交互主循环，通过 `trap cleanup_terminal EXIT` 确保恢复光标显示与终端默认属性；打印退出摘要并提示后台 `netmond.sh` 仍在运行及其 PID 与常用管理命令，保障全天流量统计不中断。

---

## 4.4 运行结果与功能验证

以下所有截图均在远端 **openEuler 22.03 LTS** 主机（`lin@hcss-ecs-bfbd`，目录 `~/fin-4`）上通过真实伪终端（PTY）交互运行录制。

### 4.4.1 远端操作系统与后台守护进程状态验证

在启动前端菜单前，首先确认远端主机的操作系统版本与内核信息，并执行 `./netmond.sh status` 检查后端采集守护进程状态：

![远端操作系统与后台守护进程状态](fin-4/images/01_env_and_daemon.png)

**结果分析**：
- 远端操作系统确认为 **openEuler 22.03 LTS**，内核版本为 `5.10.0-60.139.0.166.oe2203.x86_64`。
- 后端采集进程 `netmond.sh` 自 `2026-12-05 15:11:56` 起已在后台持续稳定运行（`PID: 9795`），自动监测主出口网卡 `eth0`（`OPERSTATE=up`），每秒刷新内存快照 `/dev/shm/netmon_1000/live.env`，每 `30s` 定期落盘至 `/home/lin/fin-4/data/daily.csv`。

---

### 4.4.2 要求 (1) 验证：主菜单布局与实时时间（精确到秒）

在远端终端执行 `./netmon.sh` 进入交互主菜单，间隔 3 秒分别截取同一运行会话中的主界面：

**时刻 $t_1$（`2026-12-10 11:36:20`）**：

![主菜单实时时钟 t1](fin-4/images/02_main_menu_t1.png)

**时刻 $t_2$（`2026-12-10 11:36:23`，3 秒后原地刷新）**：

![主菜单实时时钟 t2](fin-4/images/03_main_menu_t2.png)

**结果分析**：
- 界面分隔线、`Linux      <实时时间>` 标题栏以及 `A` / `B` / `C` / `D` 四个功能选项与题目给出的示例排版完全一致。
- 对比两张截图可见，时间从 `2026-12-10 11:36:20` 自动递增至 `2026-12-10 11:36:23`，精确到秒且采用 ANSI 光标定位原地更新，整屏菜单无滚屏、无闪烁，输入光标始终停留在 `请输入选项 [A-D]: ` 后等待按键。

---

### 4.4.3 要求 (2) 验证：输入校验与各功能执行结果

#### 4.4.3.1 非法选项输入容错

在主菜单界面按下非 `A-D` 字符 `X` 进行容错测试：

![非法输入提示](fin-4/images/04_invalid_input.png)

**结果分析**：脚本立即捕获无效输入并在输入框下方原位显示 `提示: 无效选项 'X'，请按 A-D 选择功能。`，同时保持实时时钟继续走时与光标等待状态，未发生异常退出或界面错乱。

---

#### 4.4.3.2 功能 A：实时上传、下载速率显示

在主菜单按下 `A` 进入实时速率监控视图，并在远端主机发起一次真实 HTTP/HTTPS 文件下载以观测非零网络带宽波动：

![功能 A 实时上传下载速率显示](fin-4/images/05_func_a_realtime_rate.png)

**结果分析**：
- 顶部信息栏准确显示当前时间（`2026-12-10 11:36:26`）、主出口网卡 `eth0 (up)`、后端进程 `PID: 9795` 以及内存快照采样时间（`2026-12-10 11:36:25`）。
- 中部实时速率栏清晰反映出下载过程中的双向吞吐：
  - **上传速率 (TX)**：`10.68 KB/s (0.09 Mbps)`，对数刻度进度条填充 8 格，峰值记录为 `10.68 KB/s`；
  - **下载速率 (RX)**：`1.35 MB/s (11.29 Mbps)`，对数刻度进度条填充 17 格，峰值记录为 `1.35 MB/s`。
- 底部同步汇总当日实时累计流量（`上传 2.81 MB | 下载 4.99 MB`），并提示按 `q` 或 `Ctrl+C` 返回主菜单。

---

#### 4.4.3.3 功能 B：每日上传、下载流量统计

按 `q` 返回主菜单后，按下 `B` 进入每日流量统计视图：

![功能 B 每日上传下载流量统计](fin-4/images/06_func_b_daily_traffic.png)

**结果分析**：
- 界面完整展示后端启动起点（`2026-12-05 15:11:56`）、持久化策略（每 `30s` 落盘一次，最近落盘 `2026-12-10 11:36:08`）以及存档路径 `/home/lin/fin-4/data/daily.csv`。
- 表格按日期升序完整列出连续 6 天的上传（TX）、下载（RX）及当日总流量：
  - `2026-12-05` 至 `2026-12-09` 五条历史记录正确标注为 `[已存档]`，验证了跨自然日自动日切归档机制稳定可靠；
  - `2026-12-10` 当日记录融合了磁盘存档与内存实时值（上传 `2.83 MB`、下载 `5.73 MB`、当日总流量 `8.56 MB`），标注为 `[实时累计]` 且随流量变化每秒自动刷新；
  - 表格底部自动计算多日总和：`累计合计` 上传 `27.60 MB`、下载 `19.18 MB`、总流量 `46.78 MB`。

---

#### 4.4.3.4 功能 C：Top5 远程 TCP 端口连接数统计

按 `q` 返回主菜单后，在远端主机同时存在多条发往不同外部端口的 `ESTABLISHED` TCP 连接时按下 `C` 进入统计视图：

![功能 C Top5 远程 TCP 端口连接数统计](fin-4/images/07_func_c_top5_tcp.png)

**结果分析**：
- 顶部显示统计时间（`2026-12-10 11:36:32`）、过滤状态 `ESTABLISHED` 与数据源 `ss -ntH state established`。
- 当前系统共有 **11 条** `ESTABLISHED` 状态远程 TCP 连接，分布于超过 5 个不同的远程端口；经分组、排序与 `head -n 5` 截断后，正确输出前 5 名（共覆盖 9 条连接，其余 2 条低频端口连接被准确截断）：
  - `#1` 远程端口 `80`（服务名 `http`）：3 条连接，占比 `27.3%`；
  - `#2` 远程端口 `53`（服务名 `domain`）：2 条连接，占比 `18.2%`；
  - `#3` 远程端口 `443`（服务名 `https`）：2 条连接，占比 `18.2%`；
  - `#4` 远程端口 `853`（服务名 `domain-s`）：1 条连接，占比 `9.1%`；
  - `#5` 远程端口 `10180`（非常见端口，服务名显示 `-`）：1 条连接，占比 `9.1%`。
- 同时验证了连接数相同时按端口号升序排列（`53` 排在 `443` 前，`853` 排在 `10180` 前）、`/etc/services` 常见服务名自动映射以及占比进度条可视化。

---

#### 4.4.3.5 功能 D：退出前端交互程序

按 `q` 返回主菜单后，按下 `D` 退出前端交互菜单：

![功能 D 退出前端菜单](fin-4/images/08_func_d_exit.png)

**结果分析**：
- 程序正常终止前端循环并恢复终端光标返回 Shell 提示符（`lin@hcss-ecs-bfbd ~/fin-4>`）。
- 退出提示明确告知后台采集守护进程 `netmond.sh (PID: 9795)` 仍在持续运行，并给出状态查询（`./netmond.sh status`）与停止服务（`./netmond.sh stop`）命令，确保后续每日流量统计连续无断档。

---

## 4.5 联调排查与实验总结

### 4.5.1 远端实测中发现并修复的问题

在远端 openEuler 22.03 LTS（Bash 5.1.9）实际运行功能 `[A]` 时，脚本第 248 行与第 251 行曾出现如下报错：

```text
./netmon.sh: line 248: printf: --: invalid option
```

**原因分析**：`netmon.sh` 原先使用 `printf '--------...\033[K\n'` 输出分隔线，由于格式字符串以连续连字符 `-` 开头，Bash 内置 `printf` 将其误解析为命令行选项（`--` 后的未知选项）。  
**修复方案**：在两处分隔线输出中显式加入选项终止符 `--`，修改为 `printf -- '--------...\033[K\n'` 并同步更新至远端后，功能 `[A]` 的界面渲染完全恢复正常。

### 4.5.2 实验总结

本实验在远端 **openEuler 22.03 LTS** 环境下完成了前后端分离的 Linux 网络监控 Shell 脚本系统设计与实机验证。通过 `netmond.sh` 结合 sysfs 内核计数器、`/dev/shm` 原子内存快照、定期与跨日 CSV 持久化，配合 `netmon.sh` 的 ANSI 光标原地秒级时钟、实时速率对数进度条、多日流量归并报表及 `ss`/`/proc/net/tcp` Top5 远程端口统计，全面满足并超出题目的全部功能与稳定性要求。

---

## 4.6 完整源代码

### 4.6.1 后端采集守护进程（`netmond.sh`）

```bash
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
```

### 4.6.2 前端交互菜单程序（`netmon.sh`）

```bash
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
```
