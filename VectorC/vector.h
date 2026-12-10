#include <stddef.h>

#ifndef VECTOR_H
#define VECTOR_H

//Int vector test

//Vec status enum 

//VEC_OK = 0,
//VEC_BAD_ALLOC = 1,
//VEC_BAD_IN_PARAMS = 2,
//VEC_MATH_OVERFLOW = 3,
//VEC_FREE_OK = 4,
//VEC_BAD_REALLOC = 5,
//VEC_PUSH_ERROR = 6,
//VEC_PUSH_OK = 7,
//VEC_SET_OK = 8

typedef enum vector_status vector_status;
extern vector_status global_status;

typedef struct vector_t vector_t;

vector_status vec_create(size_t initial_capacity, size_t element_size, vector_t **vec);
vector_status vec_destroy(vector_t *vec);

size_t vec_get_size(const vector_t *vec);
size_t vec_get_capacity(const vector_t* vec);
size_t vec_get_element_size(const vector_t* vec);

vector_status vec_push(vector_t *vec, void *value);
vector_status vec_pop(vector_t *vec, void *out);

vector_status vec_push_index(vector_t* vec, size_t index, void* value);
vector_status vec_pop_index(vector_t* vec, size_t index, void* out);

vector_status vec_get(vector_t *vec, size_t index, void *out);
vector_status vec_set(vector_t *vec, size_t index, void *data);

vector_status vec_print(vector_t* vec);

void vec_print_status(void);

#endif
