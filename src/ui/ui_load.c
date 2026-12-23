/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "ui.h"

static int create_window(ui_t *ui)
{
    sfVideoMode mode = {(sfVector2u){1920, 1080}, 32};

    ui->window = sfRenderWindow_create(mode, "Radar", sfClose, sfWindowed, NULL);
    if (!ui->window) {
        print_error("UI", "Failed to create window");
        return (84);
    }
    sfRenderWindow_setFramerateLimit(ui->window, 60);
    return (0);
}

int ui_load(ui_t *ui)
{
    int err = 0;

    err = create_window(ui);
    return err;
}

void ui_free(ui_t *ui)
{
    if (ui->window) {
        sfRenderWindow_destroy(ui->window);
        ui->window = NULL;
    }
}