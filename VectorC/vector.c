#include "vector.h"
#include "def.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

typedef struct vector_t {
	void* data;
	size_t size; //Current elements count
	size_t capacity; //All size with buffer
	size_t element_size; //Size of 1 element
} vector_t;

//getters

size_t vec_get_size(const vector_t* vec) { if (vec == NULL) { return SIZE_MAX; } return vec->size; }
size_t vec_get_capacity(const vector_t* vec) { if (vec == NULL) { return SIZE_MAX; } return vec->capacity; }
size_t vec_get_element_size(const vector_t* vec) { if (vec == NULL) { return SIZE_MAX; } return vec->element_size; }

//shit

vector_status vec_create(size_t initial_capacity, size_t element_size, vector_t** vector_out) {
	if (vector_out == NULL) { return VEC_BAD_IN_PARAMS; }
	*vector_out = NULL;
	if (element_size == 0) { return VEC_BAD_IN_PARAMS; }
	if (initial_capacity == 0) { initial_capacity = 5; }
	
	vector_t *vec = malloc(sizeof(*vec));

	if (vec == NULL) { return VEC_BAD_ALLOC; }
	if (initial_capacity > SIZE_MAX / element_size) { free(vec); return VEC_MATH_OVERFLOW; }
	
	vec->data = malloc(element_size * initial_capacity);
	if(vec->data == NULL) { free(vec); return VEC_BAD_ALLOC; }
	
	vec->size = 0;
	vec->capacity = initial_capacity;
	vec->element_size = element_size;

	*vector_out = vec;

	return VEC_OK;
}

vector_status vec_destroy(vector_t* vec) {
	if (vec == NULL) { return VEC_BAD_IN_PARAMS; }
	if (vec->data != NULL) { free(vec->data); }
	free(vec);

	return VEC_OK;
}

static vector_status vec_capacity_mul(vector_t* vec, size_t multiplier) {
	if (vec == NULL || vec->data == NULL) { return VEC_BAD_IN_PARAMS; }
	if (multiplier == 0) { multiplier = 2; }
	if (vec->capacity == 0) { vec->capacity = 1; }

	if (multiplier > SIZE_MAX / vec->capacity) { return VEC_MATH_OVERFLOW; }

	size_t new_capacity = vec->capacity * multiplier;

	if (new_capacity > SIZE_MAX / vec->element_size) { return VEC_MATH_OVERFLOW; }

	void *vec_temp_realloc = realloc((void*)vec->data, new_capacity * vec->element_size);
	if (vec_temp_realloc == NULL) { return VEC_BAD_REALLOC; }

	vec->data = vec_temp_realloc;
	vec->capacity = new_capacity;

	return VEC_OK;
}

vector_status vec_push(vector_t *vec, const void *value) {
	if (vec == NULL || vec->data == NULL || value == NULL) { return VEC_BAD_IN_PARAMS; }
	if (vec->size >= vec->capacity) {
		vector_status cap_st = vec_capacity_mul(vec, 2);
		if (cap_st != VEC_OK) {  return cap_st; }
	}
	memcpy((char*)vec->data+((vec->size++) * vec->element_size), value, vec->element_size);

	return VEC_OK;
}

vector_status vec_pop(vector_t* vec, void *out) {
	if (vec == NULL || vec->data == NULL || vec->size == 0 || out == NULL) { return VEC_BAD_IN_PARAMS; }
	memcpy(out, (char*)vec->data + (((vec->size--) - 1) * vec->element_size), vec->element_size);

	return VEC_OK;
}

vector_status vec_push_index(vector_t* vec, size_t index, const void* value) {
	return VEC_NOT_IMPLEMENTED; //Затычка
}

vector_status vec_pop_index(vector_t* vec, size_t index, void* out) {
	return VEC_NOT_IMPLEMENTED; //Затычка
}

vector_status vec_get(const vector_t* vec, size_t index, void* out) {
	if (vec == NULL || vec->data == NULL || out == NULL) { return VEC_BAD_IN_PARAMS; }
	if (index >= vec->size) { return VEC_BAD_IN_PARAMS; }
	memcpy(out, (char*)vec->data + (index * vec->element_size), vec->element_size);

	return VEC_OK;
}

vector_status vec_set(vector_t* vec, size_t index, const void* data) {
	if (vec == NULL || vec->data == NULL || data == NULL) { return VEC_BAD_IN_PARAMS; }
	if (index >= vec->size) { return VEC_BAD_IN_PARAMS; }

	memcpy((char*)vec->data + (index * vec->element_size), data, vec->element_size);

	return VEC_OK;
}

vector_status vec_debug_print(const vector_t* vec) {
	if (vec == NULL || vec->data == NULL) { return VEC_BAD_IN_PARAMS; }
	printf("Vector %p data:\nSize: %zu\nCapacity: %zu\n", (void*)vec, vec->size, vec->capacity);

	return VEC_OK;
}