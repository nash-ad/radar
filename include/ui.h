/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#ifndef UI_H
#define UI_H

#include <CSFML/Graphics.h>
#include <CSFML/System.h>
#include <CSFML/Audio.h>
#include "utils.h"
#include <math.h>

#define SEGMENTS 32
#define TRAIL (M_PI / 3.0f)
#define WIN_W 1920
#define WIN_H 1080
#define SCAN_RADIUS 1101.45f
#define SCAN_SPEED 1.1

typedef struct ui_s {
    sfRenderWindow *window;
    sfTexture *tower_tex;
    sfSprite *tower_sprite;
    sfTexture *plane_tex;
    sfRectangleShape *plane_shape;
    sfCircleShape *control_area;
    sfVertexArray *plane_vts;
    sfVertexArray *hitbox_vts;
    sfVertexArray *qt_vts;
    sfVertexArray *scanner;
    bool display_sprites;
    bool display_hitboxes;
    sfTexture *bg_tex;
    sfSprite *bg;
    sfFont *font;
    sfText *text;
    sfMusic *music;
    float scan_angle;
} ui_t;

int ui_load(ui_t *ui);
int ui_load_textures(ui_t *ui);
void ui_free(ui_t *ui);

#endif // UI_H
