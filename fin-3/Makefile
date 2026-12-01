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

.PHONY: all run debug clean distclean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/main.o: src/main.c include/common.h include/menu.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/menu.o: src/menu.c include/common.h include/menu.h include/sysinfo.h include/logger.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/sysinfo.o: src/sysinfo.c include/common.h include/sysinfo.h include/cmd_util.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/logger.o: src/logger.c include/common.h include/logger.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/cmd_util.o: src/cmd_util.c include/cmd_util.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

debug: $(TARGET)
	gdb ./$(TARGET)

clean:
	rm -rf $(BUILD) $(TARGET)

distclean: clean
	rm -f log.txt
