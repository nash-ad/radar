#include "parser.h"

static const char *parse_numbers(const char *s, float *values, int count)
{
    for (int i = 0; i < count; i++) {
        s = skip_blanks(s);
        if (*s == '\0') {
            return "missing field";
        }
        if (parse_number(&s, &values[i]) != 0) {
            return "invalid number";
        }
    }
    if (*skip_blanks(s) != '\0') {
        return "too many fields";
    }
    return NULL;
}

static const char *parse_aircraft(const char *s, script_t *script)
{
    float v[6];
    const char *error = parse_numbers(s, v, 6);

    if (error != NULL) {
        return error;
    }
    if (v[4] <= 0.0f) {
        return "aircraft speed must be greater than 0";
    }
    if (v[5] < 0.0f) {
        return "aircraft delay must not be negative";
    }
    if (script_push_aircraft(script, (aircraft_data_t){
        {v[0], v[1]}, {v[2], v[3]}, v[4], v[5]}) != 0) {
        return "out of memory";
    }
    return NULL;
}

static const char *parse_tower(const char *s, script_t *script)
{
    float v[3];
    const char *error = parse_numbers(s, v, 3);

    if (error != NULL) {
        return error;
    }
    if (v[2] <= 0.0f) {
        return "tower radius must be greater than 0";
    }
    if (script_push_tower(script, (tower_data_t){{v[0], v[1]}, v[2]}) != 0) {
        return "out of memory";
    }
    return NULL;
}

const char *parse_line(const char *line, script_t *script)
{
    const char *s = skip_blanks(line);

    if (*s == '\0' || *s == '#') {
        return NULL;
    }
    if (s[1] != '\0' && !is_blank(s[1])) {
        return "unknown entity type";
    }
    if (*s == 'A') {
        return parse_aircraft(s + 1, script);
    }
    if (*s == 'T') {
        return parse_tower(s + 1, script);
    }
    return "unknown entity type";
}
