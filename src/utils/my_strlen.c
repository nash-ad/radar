#include "utils.h"

int my_strlen(const char *str)
{
    int length = 0;

    if (str == NULL) {
        return -1;
    }
    while (str[length] != '\0') {
        length++;
    }
    return length;
}