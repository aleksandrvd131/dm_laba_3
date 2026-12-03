#include "vec_int.h"
#include <stdlib.h>
#include <string.h>

// реализация вектора
vec_int *vec_int_init(int32_t size, int32_t value) {
    if (size < 0) {
        return NULL;
    }
    vec_int *vec = (vec_int *)malloc(sizeof(vec_int));
    if (!vec) {
        return NULL;
    }
    vec->size = size;
    vec->capacity = (size > 8) ? size : 8;
    vec->ptr = (int32_t *)malloc(sizeof(int32_t) * (size_t)vec->capacity);
    if (!vec->ptr) {
        free(vec);
        return NULL;
    }
    for (int32_t i = 0; i < size; ++i) {
        vec->ptr[i] = value;
    }
    return vec;
}

int vec_int_destroy(vec_int *vec) {
    if (!vec) {
        return -1;
    }
    if (vec->ptr) {
        free(vec->ptr);
        vec->ptr = NULL;
    }
    free(vec);
    return 0;
}

int vec_int_reserve(vec_int *vec, int32_t new_capacity) {
    if (!vec || new_capacity < 0) {
        return -1;
    }
    if (new_capacity <= vec->capacity) {
        return 0;
    }
    int32_t *tmp = (int32_t *)realloc(vec->ptr, sizeof(int32_t) * (size_t)new_capacity);
    if (!tmp) {
        return -1;
    }
    vec->ptr = tmp;
    vec->capacity = new_capacity;
    return 0;
}

int vec_int_set_size(vec_int *vec, int32_t size) {
    if (!vec || size < 0) {
        return -1;
    }
    if (size > vec->capacity) {
        if (vec_int_reserve(vec, size) != 0) {
            return -1;
        }
    }
    if (size > vec->size) {
        for (int32_t i = vec->size; i < size; ++i) {
            vec->ptr[i] = 0;
        }
    }
    vec->size = size;
    return 0;
}

int32_t vec_int_get_size(const vec_int *vec) {
    if (!vec) {
        return 0;
    }
    return vec->size;
}

int vec_int_set(vec_int *vec, int32_t index, int32_t value) {
    if (!vec || !vec->ptr || index < 0 || index >= vec->size) {
        return -1;
    }
    vec->ptr[index] = value;
    return 0;
}

int vec_int_get(const vec_int *vec, int32_t index, int32_t *value) {
    if (!vec || !vec->ptr || index < 0 || index >= vec->size || !value) {
        return 1;
    }
    *value = vec->ptr[index];
    return 0;
}

int vec_int_push(vec_int *vec, int32_t value) {
    if (!vec) {
        return -1;
    }
    if (vec->size >= vec->capacity) {
        int32_t new_cap = (vec->capacity < 8) ? 8 : (vec->capacity * 2);
        if (vec_int_reserve(vec, new_cap) != 0) {
            return -1;
        }
    }
    vec->ptr[vec->size] = value;
    vec->size++;
    return 0;
}
