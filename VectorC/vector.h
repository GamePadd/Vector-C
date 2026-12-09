#include <stddef.h>

#ifndef VECTOR_H
#define VECTOR_H

//Int vector test

typedef struct vector_t vector_t;

vector_t* vec_create(size_t initial_capacity, size_t element_size);
void vec_destroy(vector_t* vec);

int vec_push(vector_t *vec, void *value);
int vec_pop(vector_t *vec, void *out);

int vec_get(vector_t *vec, int index, void *out);
int vec_set(vector_t *vec, void *index);

void vec_print(vector_t* vec);

#endif
