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
