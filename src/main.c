/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "utils.h"
#include "controller.h"
#include "parser.h"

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

int launcher(const char *sscript_path)
{
    script_t script = {0};
    ecs_t ecs = {0};

    if (script_load(sscript_path, &script) != 0) {
        return 84;
    }
    if (ecs_load(&ecs, &script) != 0) {
        script_free(&script);
        return 84;
    }

    // Here you would typically call the function that starts the simulation
    // For example: run_simulation(&ecs);

    ecs_free(&ecs);
    script_free(&script);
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
