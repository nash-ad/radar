
// This Entity Component System (ECS) uses a Sparse Set to
// store entities and their components.

#ifndef ECS_H
    #define ECS_H

    #include "vec2.h"

typedef struct entity_id {
    unsigned int id;
} entity_id_t;

#define ENTITY_ID_NULL (entity_id_t){0}
#define ENTITY_ID_INVALID (entity_id_t){UINT_MAX}
#define ENTITY_ID_IS_NULL(e) ((e).id == ENTITY_ID_NULL.id)
#define ENTITY_ID_IS_INVALID(e) ((e).id == ENTITY_ID_INVALID.id)

typedef struct sparse_set {
    unsigned int *dense_ids;
    size_t size;
    size_t capacity;
} sparse_set_t;

typedef struct dense_set {
    entity_id_t *dense;
    size_t size;
    size_t capacity;
} dense_set_t;

#endif // ECS_H