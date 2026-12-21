#include "utils.h"

void print_help(void)
{
    my_putstr("Air traffic simulation panel\n"
        "USAGE\n"
        "  ./my_radar [OPTIONS] path_to_script\n"
        "    path_to_script The path to the script file.\n"
        "OPTIONS\n"
        "  -h   print the usage and quit.\n"
        "USER INTERACTIONS\n"
        "  'L' key  enable/disable hitboxes and areas.\n"
        "  'S' key  enable/disable sprites.\n", 1);
}

int main(int ac, char **av)
{
    if (ac != 2) {
        printf("Bad arguments: %d is given but one is required\nTry -h\n", ac - 1);
        return 84;
    }
    if (my_strcmp(av[1], "-h") == 0) {
        print_help();
        return 0;
    }
    //launch_radar(av[1]);
    return 0;
}
