/*
** EPITECH PROJECT, 2026
** radar
** File description:
** load textures
*/

#include "ui.h"

static int create_entities_textures(ui_t *ui)
{   
    ui->tower_tex = sfTexture_createFromFile(
        "assets/textures/control_tower_500x500.png", NULL);
    if (!ui->tower_tex) {
        print_error("UI", "Failed to create tower texture");
        return 84;
    }
    ui->plane_tex = sfTexture_createFromFile(
        "assets/textures/airplane_20x20.png", NULL);
    if (!ui->plane_tex) {
        print_error("UI", "Failed to create plane texture");
        return 84;
    }
    ui->tower_sprite = sfSprite_create(ui->tower_tex);
    if (!ui->tower_sprite) {
        print_error("UI", "Failed  to create tower sprite");
        return 84;
    }
    sfSprite_setOrigin(ui->tower_sprite, (sfVector2f){250, 490});
    sfSprite_setScale(ui->tower_sprite, (sfVector2f){0.25, 0.25});
    return 0;
}

static int create_env_textures(ui_t *ui)
{
    ui->bg_tex = sfTexture_createFromFile(
        "assets/textures/world_map_1920x1080.png", NULL);
    if (!ui->bg_tex) {
        print_error("UI", "Failed to create background texture");
        return 84;
    }
    ui->bg = sfSprite_create(ui->bg_tex);
    if (!ui->bg) {
        print_error("UI", "Failed to create background sprite");
        return 84;
    }
    return 0;
}

int ui_load_textures(ui_t *ui)
{
    int err = 0;

    err |= create_entities_textures(ui);
    err |= create_env_textures(ui);
    return err;
}