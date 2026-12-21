#include <stdlib.h>
#include "parser.h"

static void *grow(void *old, size_t *capacity, size_t elem_size)
{
    size_t new_cap = (*capacity == 0) ? SCRIPT_INITIAL_CAPACITY
        : *capacity * 2;
    char *fresh = malloc(new_cap * elem_size);
    const char *src = old;

    if (fresh == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < *capacity * elem_size; i++) {
        fresh[i] = src[i];
    }
    free(old);
    *capacity = new_cap;
    return fresh;
}

int script_push_aircraft(script_t *script, aircraft_data_t aircraft)
{
    void *fresh;

    if (script->aircraft_count == script->aircraft_cap) {
        fresh = grow(script->aircrafts, &script->aircraft_cap,
            sizeof(*script->aircrafts));
        if (fresh == NULL) {
            return -1;
        }
        script->aircrafts = fresh;
    }
    script->aircrafts[script->aircraft_count++] = aircraft;
    return 0;
}

int script_push_tower(script_t *script, tower_data_t tower)
{
    void *fresh;

    if (script->tower_count == script->tower_cap) {
        fresh = grow(script->towers, &script->tower_cap,
            sizeof(*script->towers));
        if (fresh == NULL) {
            return -1;
        }
        script->towers = fresh;
    }
    script->towers[script->tower_count++] = tower;
    return 0;
}

void script_free(script_t *script)
{
    my_putstr("Freeing script data...\n", 1);
    if (script == NULL) {
        return;
    }
    free(script->aircrafts);
    free(script->towers);
    script->aircrafts = NULL;
    script->towers = NULL;
    script->aircraft_count = 0;
    script->aircraft_cap = 0;
    script->tower_count = 0;
    script->tower_cap = 0;
}
