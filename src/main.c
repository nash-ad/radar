/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "utils.h"
#include "controller.h"
#include "parser.h"

int launcher(const char *script_path)
{
    controller_t *ctl = NULL;

    if (controller_init(&ctl, script_path)) {
        controller_free(ctl);
        return 84;
    }
    my_putstr("Starting simulation\n", 1);
    controller_run_simulation(ctl);
    controller_free(ctl);
    return 0;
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
    return(launcher(av[1]));
}
