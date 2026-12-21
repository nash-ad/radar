#include "parser.h"
#include "utils.h"

static void put_number(size_t n, int fd)
{
    char buf[21];
    int i = 20;

    buf[i] = '\0';
    do {
        i--;
        buf[i] = '0' + n % 10;
        n /= 10;
    } while (n > 0);
    my_putstr(buf + i, fd);
}

void parser_error(const char *path, size_t line, const char *reason)
{
    my_putstr("my_radar: ", 2);
    my_putstr(path, 2);
    if (line > 0) {
        my_putstr(":", 2);
        put_number(line, 2);
    }
    my_putstr(": ", 2);
    my_putstr(reason, 2);
    my_putstr("\n", 2);
}
