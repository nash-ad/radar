/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#include "ui.h"

static int create_window_music(ui_t *ui)
{
    sfVideoMode mode = {(sfVector2u){1920, 1080}, 32};

    ui->window = sfRenderWindow_create(mode, "Radar", sfClose, sfWindowed, NULL);
    if (!ui->window) {
        print_error("UI", "Failed to create window");
        return (84);
    }
    sfRenderWindow_setFramerateLimit(ui->window, 240);
    ui->music = sfMusic_createFromFile("assets/audio/lofi_radar.ogg");
    if (!ui->music) {
        print_error("UI", "Failed to load music");
        return 84;
    }
    sfMusic_setLooping(ui->music, true);
    sfMusic_setVolume(ui->music, 40.f);
    return (0);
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

static int create_vertexarrays(ui_t *ui)
{
    ui->plane_vts = sfVertexArray_create();
    if (!ui->plane_vts)
        return 1;
    sfVertexArray_setPrimitiveType(ui->plane_vts, sfTriangles);
    ui->hitbox_vts = sfVertexArray_create();
    if (!ui->hitbox_vts)
        return 1;
    sfVertexArray_setPrimitiveType(ui->hitbox_vts, sfLines);
    ui->qt_vts = sfVertexArray_create();
    if (!ui->qt_vts)
        return 1;
    sfVertexArray_setPrimitiveType(ui->qt_vts, sfLines);
    ui->scanner = sfVertexArray_create();
    if (!ui->scanner)
        return 1;
    sfVertexArray_setPrimitiveType(ui->scanner, sfTriangleFan);
    sfVertexArray_resize(ui->scanner, SEGMENTS + 2);
    return 0;
}

int load_fonts_texts(ui_t *ui)
{
    ui->font = sfFont_createFromFile(
        "assets/fonts/JetBrainsMono-VariableFont_wght.ttf");
    if (!ui->font) {
        print_error("UI", "Failed to load font");
        return 84;
    }
    ui->text = sfText_create(ui->font);
    if (!ui->text) {
        print_error("UI", "Failed to create text");
        return 84;
    }
    sfText_setCharacterSize(ui->text, 14);
    return 0;
}

int ui_load(ui_t *ui)
{
    int err = 0;

    err |= create_window_music(ui);
    err |= create_plane_shape(ui);
    err |= create_control_area_shape(ui);
    err |= create_vertexarrays(ui);
    err |= ui_load_textures(ui);
    err |= load_fonts_texts(ui);
    ui->display_hitboxes = true;
    ui->display_sprites = true;
    ui->scan_angle = 0;
    return err;
}

void ui_subfree(ui_t *ui)
{
    if (ui->tower_tex)
        sfTexture_destroy(ui->tower_tex);
    if (ui->plane_tex)
        sfTexture_destroy(ui->plane_tex);
    if (ui->tower_sprite)
        sfSprite_destroy(ui->tower_sprite);
    if (ui->bg)
        sfSprite_destroy(ui->bg);
    if (ui->bg_tex)
        sfTexture_destroy(ui->bg_tex);
    if (ui->font)
        sfFont_destroy(ui->font);
    if (ui->text)
        sfText_destroy(ui->text);
    if (ui->music)
        sfMusic_destroy(ui->music);
    if (ui->scanner)
        sfVertexArray_destroy(ui->scanner);
}

void ui_free(ui_t *ui)
{
    my_putstr("Freeing ui ressources...\n", 1);
    if (ui->window)
        sfRenderWindow_destroy(ui->window);
    if (ui->plane_shape)
        sfRectangleShape_destroy(ui->plane_shape);
    if (ui->control_area)
        sfCircleShape_destroy(ui->control_area);
    if (ui->plane_vts)
        sfVertexArray_destroy(ui->plane_vts);
    if (ui->hitbox_vts)
        sfVertexArray_destroy(ui->hitbox_vts);
    if (ui->qt_vts)
        sfVertexArray_destroy(ui->qt_vts);
    ui_subfree(ui);
    memset(ui, 0, sizeof(ui_t));
}
