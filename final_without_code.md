# 第一题：vim 命令

## 1.1 实验运行环境证明（openEuler）

本实验在搭载 **openEuler 22.03 LTS** 操作系统的主机上完成，终端环境查验截屏如下：

![openEuler 运行环境证明](fin-1/oe.png)

## 1.2 d3.c 原文与打开方式

在终端中执行 `vim ./d3.c`（或 `vi d3.c`）打开源文件，并可在底行模式输入 `:set nu` 显示行号以便定位各处错误：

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
