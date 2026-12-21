/*
** EPITECH PROJECT, 2025
** my_radar
** File description:
** main
*/

#ifndef PARSER_H
#define PARSER_H

#include "utils.h"
#include "vec2.h"

#define SCRIPT_INITIAL_CAPACITY 16
#define PARSER_MAX_VALUE 1e9
#define PARSER_MAX_PRECISION 1e18

typedef struct aircraft_data_s {
    vec2_t start;
    vec2_t end;
    float speed;
    float delay;
} aircraft_data_t;

typedef struct tower_data_s {
    vec2_t pos;
    float radius;
} tower_data_t;

typedef struct script_s {
    aircraft_data_t *aircrafts;
    size_t aircraft_count;
    size_t aircraft_cap;
    tower_data_t *towers;
    size_t tower_count;
    size_t tower_cap;
} script_t;

int script_load(const char *path, script_t *out);
void script_free(script_t *script);

int script_push_aircraft(script_t *script, aircraft_data_t aircraft);
int script_push_tower(script_t *script, tower_data_t tower);

int is_blank(char c);
const char *skip_blanks(const char *str);
int parse_number(const char **cursor, float *out);

const char *parse_line(const char *line, script_t *script);

void parser_error(const char *path, size_t line, const char *reason);

#endif /* PARSER_H */
