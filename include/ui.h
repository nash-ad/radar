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
#include "utils.h"

typedef struct ui_s {
    sfRenderWindow *window;
    sfTexture *tower_tex;
    sfSprite *tower_sprite;
    sfTexture *plane_tex;
    sfRectangleShape *plane_shape;
    sfCircleShape *control_area;
    sfVertexArray *plane_vts;
    sfVertexArray *hitbox_vts;
    bool display_sprites;
    bool display_hitboxes;
} ui_t;

int ui_load(ui_t *ui);
void ui_free(ui_t *ui);

#endif // UI_H
