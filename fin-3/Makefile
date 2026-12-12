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
