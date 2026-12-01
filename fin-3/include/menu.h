#ifndef MENU_H
#define MENU_H

#include <stddef.h>

void print_menu(void);
int read_user_input(char *raw_buf, size_t buf_size, char *normalized_choice);
int handle_menu_choice(const char *raw_input, char choice, int *running);

#endif /* MENU_H */
