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

static int create_textures(ui_t *ui)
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
    sfSprite_setOrigin(ui->tower_sprite, (sfVector2f){490, 250});
    return 0;
}

static int create_plane_shape(ui_t *ui)
{
    ui->plane_shape = sfRectangleShape_create();
    if (!ui->plane_shape) {
        print_error("UI", "Failed to create plane shape");
        return 84;
    }
    sfRectangleShape_setSize(ui->plane_shape, (sfVector2f){20, 20});
    sfRectangleShape_setOutlineThickness(ui->plane_shape, 2);
    sfRectangleShape_setOutlineColor(ui->plane_shape,
        sfColor_fromRGB(0, 255, 255));
    sfRectangleShape_setTexture(ui->plane_shape, ui->plane_tex, true);
    return 0;
}

static int create_control_area_shape(ui_t *ui)
{
    ui->control_area = sfCircleShape_create();
    if (!ui->control_area) {
        print_error("UI", "Failed to create control area shape");
        return 84;
    }
    sfCircleShape_setOutlineThickness(ui->control_area, 2);
    sfCircleShape_setOutlineColor(ui->control_area, sfColor_fromRGB(255, 0, 255));
    sfCircleShape_setFillColor(ui->control_area,
        sfColor_fromRGBA(255, 0, 255, 50));
    sfCircleShape_setRadius(ui->control_area, 5);
    sfCircleShape_setOrigin(ui->control_area, (sfVector2f){5, 5});
    return 0;
}

int ui_load(ui_t *ui)
{
    int err = 0;
    sfVector2f pos[4] = {
        (sfVector2f){0, 0},
        (sfVector2f){20, 0},
        (sfVector2f){20, 20},
        (sfVector2f){0, 20}
        };
    sfVector2f texcoords[4] = {
        (sfVector2f){0, 0},
        (sfVector2f){20, 0},
        (sfVector2f){20, 20},
        (sfVector2f){0, 20}
        };
    int order[6] = {0, 1, 2, 0, 2, 3};

    err = create_window(ui);
    err |= create_textures(ui);
    err |= create_plane_shape(ui);
    err |= create_control_area_shape(ui);
    ui->vertices = sfVertexArray_create();
    sfVertexArray_setPrimitiveType(ui->vertices, sfTriangles);
    sfVertexArray_resize(ui->vertices, 6);
    for (size_t i = 0; i < 6; i++) {
        sfVertex *v = sfVertexArray_getVertex(ui->vertices, i);
        v->color = sfWhite;
        v->position = pos[order[(int)i]];
        v->texCoords = texcoords[order[(int)i]];
    }
    return err;
}

void ui_free(ui_t *ui)
{
    if (ui->window)
        sfRenderWindow_destroy(ui->window);
    if (ui->tower_tex)
        sfTexture_destroy(ui->tower_tex);
    if (ui->plane_tex)
        sfTexture_destroy(ui->plane_tex);
    if (ui->tower_sprite)
        sfSprite_destroy(ui->tower_sprite);
    if (ui->plane_shape)
        sfRectangleShape_destroy(ui->plane_shape);
    if (ui->control_area)
        sfCircleShape_destroy(ui->control_area);
    if (ui->vertices)
        sfVertexArray_destroy(ui->vertices);
    memset(ui, 0, sizeof(ui_t));
}
