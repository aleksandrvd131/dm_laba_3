#pragma once
#include <stdint.h>
#include <stddef.h>

// Динамический массив 32-битных целых чисел
typedef struct {
    int32_t capacity;
    int32_t size;
    int32_t *ptr;
} vec_int;

// Создание вектора размера size, заполненного значением value
vec_int *vec_int_init(int32_t size, int32_t value);

// Освобождение памяти вектора
int vec_int_destroy(vec_int *vec);

// Изменение логического размера вектора
int vec_int_set_size(vec_int *vec, int32_t size);

// Получение текущего размера вектора
int32_t vec_int_get_size(const vec_int *vec);

// Запись значения по индексу
int vec_int_set(vec_int *vec, int32_t index, int32_t value);

// Чтение значения по индексу в *value
int vec_int_get(const vec_int *vec, int32_t index, int32_t *value);

// Добавление элемента в конец вектора
int vec_int_push(vec_int *vec, int32_t value);

// Резервирование памяти под capacity элементов
int vec_int_reserve(vec_int *vec, int32_t new_capacity);
