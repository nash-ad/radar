#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

void print_help(void);
int my_strlen(const char *str);
int my_strcmp(const char *s1, const char *s2);
int my_putstr(const char *str, int output_fd);
void print_error(const char *module, const char *reason);

#endif /* !UTILS_H */