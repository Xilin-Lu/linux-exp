# Linux C 语言命令行交互菜单实验报告

## 1. 实验运行环境证明（openEuler 远程服务器）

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

![远程服务器运行 openEuler 22.03 LTS 系统环境证明](assets/openeuler_env.png)

---

## 2. 实验题目与要求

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

## 3. 项目结构与文件依赖关系图

### 3.1 项目目录结构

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

### 3.2 文件依赖关系图

文件依赖与构建关系图使用 Graphviz（`assets/dependency.dot`）绘制，通过命令 `dot -Tpng -Gdpi=200 assets/dependency.dot -o assets/dependency.png` 渲染输出：

![项目文件依赖与构建关系图](assets/dependency.png)

### 3.3 模块依赖与职责说明

| 目标文件 | 依赖的源文件与头文件 | 核心职责 |
| :--- | :--- | :--- |
| `build/main.o` | `src/main.c`、`include/common.h`、`include/menu.h` | 程序入口，维护交互循环并处理 EOF 异常退出 |
| `build/menu.o` | `src/menu.c`、`include/common.h`、`include/menu.h`、`include/sysinfo.h`、`include/logger.h` | 打印菜单、读取与标准化用户输入、分发 A–F 功能并触发日志记录 |
| `build/sysinfo.o` | `src/sysinfo.c`、`include/common.h`、`include/sysinfo.h`、`include/cmd_util.h` | 实现选项 A–E 对应的硬件及系统运行状态采集 |
| `build/logger.o` | `src/logger.c`、`include/common.h`、`include/logger.h` | 获取精确到秒的执行时间，按统一格式追加写入 `log.txt` |
| `build/cmd_util.o` | `src/cmd_util.c`、`include/cmd_util.h` | 封装 `popen()` 命令输出捕获、`vsnprintf()` 安全拼接与单行内核文件读取 |

---

## 4. 设计思路与核心实现

### 4.1 总体架构与解耦思路

为满足多文件协作与高可维护性要求，系统按“**控制入口 → 交互调度 → 业务采集 / 日志落盘 → 底层工具**”四层拆分，呈无环依赖（DAG）：

1. **输出与日志一致性设计**：如果直接用 `system()` 打印系统信息，标准输出无法同步写入 `log.txt`。因此本设计在 `src/cmd_util.c` 中封装 `run_command_append()`（基于 `popen()` + `fgets()`）和 `append_text()`（基于 `vsnprintf()`），先将所有查询结果统一汇入缓冲区 `output_buf`，再由 `handle_menu_choice()` 一次打印到终端并原样交给 `log_interaction()` 写入 `log.txt`，保证屏幕显示与日志记录完全一致且杜绝缓冲区溢出。
2. **输入健壮性与容错处理**：`read_user_input()` 使用 `fgets()` 整行读取而非 `scanf("%c")`，避免残留换行符影响下一轮菜单输入；自动去除首尾空白，兼容大小写输入（如 `a` 自动归一化为 `A`），对多字符输入、非法字母、空行及 `EOF` 均提供安全提示并记录日志。

### 4.2 各菜单选项（A–F）采集方案

| 选项 | 功能名称 | 数据源与实现方式 |
| :--- | :--- | :--- |
| **A** | 查看 CPU 硬件信息 | 调用 `lscpu`（过滤冗长的 `Flags:` 与 `Vulnerability ` 条目），展示架构、位宽、地址宽度、逻辑核/物理核/线程数、型号、虚拟化类型及 L1/L2/L3 缓存信息 |
| **B** | 查看进程运行信息 | 通过 `ps -e --no-headers \| wc -l` 统计系统总进程数，再调用 `ps -eo pid,ppid,user,%cpu,%mem,stat,comm --sort=-%cpu \| head -n 16` 展示按 CPU 占用降序的前 15 个进程 |
| **C** | 查看内存硬件与使用信息 | 硬件信息采用 `lsmem --summary`（在线/离线总内存与内存块大小，无需 root 权限）；使用信息结合 `free -h` 与 `/proc/meminfo` 核心字段（`MemTotal`/`MemFree`/`MemAvailable`/`Buffers`/`Cached`/`SwapTotal`/`SwapFree`） |
| **D** | 查看存储设备硬件与使用信息 | 硬件信息使用 `lsblk -o NAME,SIZE,TYPE,TRAN,ROTA,MODEL`，并遍历 `/sys/block/*/device/{model,name}` 补充物理块设备硬件型号标识；使用信息调用 `df -hT -x tmpfs -x devtmpfs -x squashfs` 并对重复挂载设备去重 |
| **E** | 查看系统版本信息 | 组合 `uname -a`、`/etc/os-release` 关键发行版字段以及 `/proc/version` 内核编译信息 |
| **F** | 退出 | 输出告别提示、将退出记录写入 `log.txt`，并置主循环标志 `*running = 0` 正常结束 |

### 4.3 日志记录格式设计（`src/logger.c`）

日志模块通过 `time()` 与线程安全的 `localtime_r()` + `strftime("%Y-%m-%d %H:%M:%S")` 生成执行时间戳，以追加模式（`"a"`）写入 `log.txt`。每条记录均包含明确分隔线、执行时间、用户输入选项（含功能名称）与完整显示信息：

```c
fprintf(fp, "============================================================\n");
fprintf(fp, "执行时间: %s\n", time_buf);
fprintf(fp, "用户输入选项: %s (%s)\n", input_str, action_str);
fprintf(fp, "显示信息:\n%s", output_str);
```

### 4.4 `Makefile` 项目管理设计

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

## 5. 编译过程与结果

将项目源码与 `Makefile` 部署至远程 openEuler 服务器 `~/fin-3` 目录，通过 `ssh grade31` 登录后执行 `make clean && make` 进行全量清洁编译，并检查生成的目标文件与可执行文件。在 `gcc (GCC) 10.3.1` 与 `-Wall -Wextra` 下，全部 5 个模块均零警告、零错误完成编译并链接为可执行程序 `sysmenu`（`33K`）：

![远程 openEuler Makefile 编译过程与产物截图](assets/build_run.png)

同时在远程主机上验证了增量编译机制：仅更新 `src/sysinfo.c` 时间戳后再次执行 `make`，构建系统仅重新编译 `build/sysinfo.o` 并重新链接 `sysmenu`，其余未改动模块保持缓存，符合预期依赖规则。

---

## 6. 程序运行过程与结果展示

### 6.1 交互运行过程（选项 A、B、C 与 F）

通过 `ssh grade31` 登录远程 openEuler 服务器，在 `~/fin-3` 下运行 `./sysmenu`，依次输入 `A`（CPU 硬件信息：`x86_64`、2 核、KVM 全虚拟化、L1/L2/L3 缓存）、`B`（进程运行信息：系统总进程数 `110` 及按 CPU 占用排序的前 15 个进程）、`C`（内存硬件与使用信息：`lsmem` 展示 `4G` 在线内存与 `128M` 内存块，`free -h` 与 `/proc/meminfo` 展示当前占用详情）及 `F`（退出），菜单渲染与各项数据输出清晰完整：

![远程 openEuler 运行过程截图一：选项 A、B、C 与退出](assets/run_menu_1.png)

### 6.2 交互运行过程（选项 D、E、非法输入 Z、F 与日志验证）

再次登录远程 openEuler 服务器运行 `./sysmenu`，依次测试 `D`（存储设备硬件与使用信息：展示 `50G` 磁盘 `vda`/`vda1` 与 `ext4` 根分区使用率 `6%`）、`E`（系统版本信息：展示 `openEuler 22.03 LTS` 与内核 `5.10.0-60.139.0.166.oe2203.x86_64`）、`Z`（非法选项容错处理）和 `F`（退出），随后在远程终端执行 `grep -E '^(执行时间|用户输入选项):' log.txt && tail -n 16 log.txt`，确认全部交互记录均已准确追加落盘：

![远程 openEuler 运行过程截图二：选项 D、E、非法输入与 log.txt 验证](assets/run_menu_2.png)

### 6.3 `log.txt` 记录内容摘录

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

## 7. GDB 调试过程

通过 `ssh grade31` 登录远程 openEuler 服务器，在 `~/fin-3` 下使用 `gdb -q ./sysmenu`（`GNU gdb (GDB) openEuler 11.1-7.oe2203`）对带调试符号的可执行文件开展动态调试，验证关键控制流与参数传递：

1. **设置断点**：分别在主入口 `main`（`src/main.c:7`）、菜单分发函数 `handle_menu_choice`（`src/menu.c:51`）与日志函数 `log_interaction`（`src/logger.c:11`）设置断点，并通过 `info breakpoints` 确认断点列表；
2. **启动与单步跟踪**：执行 `run` 命中 `main` 断点（`int running = 1;`）后，使用 `next` 单步执行至 `char choice = '\0';`，再执行 `continue` 进入菜单交互并输入选项 `E`；
3. **变量与调用栈检查**：命中 `handle_menu_choice` 断点后，通过 `print choice` 确认参数值为 `69 'E'`，`print raw_input` 确认字符串为 `"E"`，`backtrace 3` 查看调用栈 `#0 handle_menu_choice <- #1 main (src/main.c:21)`；
4. **日志参数验证与正常退出**：继续执行至 `log_interaction` 断点，通过 `print action_name` 验证操作标题为 `"查看系统版本信息"`，同时可见 `display_output` 已完整捕获 openEuler 22.03 LTS 的系统版本信息；随后输入 `F` 验证退出分支 `choice = 70 'F'`，执行 `disable breakpoints` 与 `continue` 观察程序以 `[Inferior 1 (process 4481) exited normally]` 正常结束。

![远程 openEuler GDB 断点调试、变量与调用栈检查截图](assets/gdb_debug.png)

---

## 8. 实验总结

1. **openEuler 远程开发与验证**：全流程在远程 openEuler 22.03 LTS 服务器上完成源码构建、交互运行、日志落盘与 GDB 调试，验证了代码在标准企业级 Linux 发行版上的良好可移植性。
2. **多文件模块化开发**：将菜单展示、系统信息采集、命令捕获与日志记录解耦至独立的 `.h`/`.c` 文件中，降低了模块耦合度；配合 Graphviz 绘制依赖关系图，可以直观审视各文件的 `#include` 与编译链接依赖。
3. **Makefile 自动化构建**：通过显式声明头文件依赖关系并配合 `-Wall -Wextra -g -O0` 选项，既实现了严格的代码质量检查和高效增量编译，又为后续 GDB 调试提供了完整符号支持。
4. **Linux 系统信息采集与日志同步**：通过封装 `popen()` 管道读取与 `/proc`、`/sys` 内核虚拟文件系统接口，在非 root 环境下准确采集了 CPU、进程、内存、存储及内核版本信息，并确保终端展示与 `log.txt` 日志内容完全一致。
5. **GDB 调试实践**：借助断点、单步执行、变量检查和调用栈回溯，能够清晰验证多模块间的参数传递与状态变更，显著提升了排错与程序验证效率。
