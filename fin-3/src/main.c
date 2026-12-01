#include "common.h"
#include "menu.h"

#include <stdio.h>

int main(void) {
    int running = 1;
    char raw_input[INPUT_BUF_SIZE];
    char choice = '\0';

    while (running) {
        print_menu();
        printf("请输入选项 (A-F): ");
        fflush(stdout);

        if (!read_user_input(raw_input, sizeof(raw_input), &choice)) {
            printf("\n检测到输入结束 (EOF)，程序退出。\n");
            break;
        }

        handle_menu_choice(raw_input, choice, &running);
    }

    return 0;
}
