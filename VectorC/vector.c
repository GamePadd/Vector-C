#include "vector.h"
#include "def.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef enum {
	VEC_OK = 0,
	VEC_BAD_ALLOC = 1,
	VEC_BAD_IN_PARAMS = 2,
	VEC_MATH_OVERFLOW = 3,
	VEC_FREE_OK = 4,
	VEC_BAD_REALLOC = 5,
	VEC_PUSH_ERROR = 6,
	VEC_PUSH_OK = 7,
	VEC_SET_OK = 8
} vector_status;

vector_status global_status = VEC_OK;

typedef struct vector_t {
	void* data;
	size_t size; //Current elements count
	size_t capacity; //All size with buffer
	size_t element_size; //Size of 1 element
} vector_t;

//getters

size_t vec_get_size(const vector_t* vec) { return vec->size; }
size_t vec_get_capacity(const vector_t* vec) { return vec->capacity; }
size_t vec_get_element_size(const vector_t* vec) { return vec->element_size; }

//shit

vector_status vec_create(size_t initial_capacity, size_t element_size, vector_t** vector_out) {
	if (element_size == 0) { global_status = VEC_BAD_IN_PARAMS; return VEC_BAD_IN_PARAMS; }
	if (initial_capacity == 0) { initial_capacity = 5; }
	
	vector_t *vec = malloc(sizeof(*vec));

	if (vec == NULL) { global_status = VEC_BAD_ALLOC; return VEC_BAD_ALLOC; }
	if (initial_capacity > SIZE_MAX / element_size) { free(vec); global_status = VEC_MATH_OVERFLOW; return VEC_MATH_OVERFLOW; }
	
	vec->data = malloc(element_size * initial_capacity);
	if(vec->data == NULL) { free(vec); global_status = VEC_BAD_ALLOC; return VEC_BAD_ALLOC; }
	
	vec->size = 0;
	vec->capacity = initial_capacity;
	vec->element_size = element_size;

	*vector_out = vec;

	global_status = VEC_OK;
	return VEC_OK;
}

vector_status vec_destroy(vector_t* vec) {
	if (vec == NULL) { global_status = VEC_BAD_IN_PARAMS; return VEC_BAD_IN_PARAMS; }
	if (vec->data != NULL) { free(vec->data); }
	free(vec);

	global_status = VEC_FREE_OK;
	return VEC_FREE_OK;
}

static vector_status vec_capacity_mul(vector_t* vec, size_t multiplier) {
	if (vec == NULL || vec->data == NULL) { global_status = VEC_BAD_IN_PARAMS; return VEC_BAD_IN_PARAMS; }
	if (multiplier == 0) { multiplier = 2; }
	if (vec->capacity == 0) { vec->capacity = 1; }

	if (multiplier > SIZE_MAX / vec->capacity) { global_status = VEC_MATH_OVERFLOW; return VEC_MATH_OVERFLOW; }

	size_t new_capacity = vec->capacity * multiplier;

	if (new_capacity > SIZE_MAX / vec->element_size) { global_status = VEC_MATH_OVERFLOW; return VEC_MATH_OVERFLOW; }

	void *vec_temp_realloc = realloc((void*)vec->data, new_capacity * vec->element_size);
	if (vec_temp_realloc == NULL) { global_status = VEC_BAD_REALLOC; return VEC_BAD_REALLOC; }

	vec->data = vec_temp_realloc;
	vec->capacity = new_capacity;

	global_status = VEC_OK;
	return VEC_OK;
}

vector_status vec_push(vector_t *vec, void *value) {
	if (vec == NULL || vec->data == NULL) { global_status = VEC_BAD_IN_PARAMS; return VEC_BAD_IN_PARAMS; }
	if (vec->size >= vec->capacity) {
		if (vec_capacity_mul(vec, 2) != VEC_OK) { global_status = VEC_PUSH_ERROR; return VEC_PUSH_ERROR; }
	}
	memcpy((char*)vec->data+((vec->size++) * vec->element_size), value, vec->element_size);

	global_status = VEC_PUSH_OK;
	return VEC_PUSH_OK;
}

vector_status vec_pop(vector_t* vec, void *out) {
	if (vec == NULL || vec->data == NULL || vec->size == 0 || out == NULL) { global_status = VEC_BAD_IN_PARAMS; return VEC_BAD_IN_PARAMS; }
	memcpy(out, (char*)vec->data + (((vec->size--) - 1) * vec->element_size), vec->element_size);

	global_status = VEC_OK;
	return VEC_OK;
}

vector_status vec_push_index(vector_t* vec, size_t index, void* value) {
	global_status = VEC_OK;
	return VEC_OK; //Затычка
}

vector_status vec_pop_index(vector_t* vec, size_t index, void* out) {
	global_status = VEC_OK;
	return VEC_OK; //Затычка
}

vector_status vec_get(vector_t* vec, size_t index, void* out) {
	if (vec == NULL || vec->data == NULL || out == NULL || vec->size == 0 ) { global_status = VEC_BAD_IN_PARAMS; return VEC_BAD_IN_PARAMS; }
	if (index < 0 || index > vec->size - 1) { global_status = VEC_BAD_IN_PARAMS; return VEC_BAD_IN_PARAMS; }
	memcpy(out, (char*)vec->data + (index * vec->element_size), vec->element_size);

	global_status = VEC_OK;
	return VEC_OK;
}

vector_status vec_set(vector_t* vec, size_t index, void* data) {
	if (vec == NULL || vec->data == NULL) { global_status = VEC_BAD_IN_PARAMS; return VEC_BAD_IN_PARAMS; }
	if (index < 0 || index > vec->size - 1) { global_status = VEC_BAD_IN_PARAMS; return VEC_BAD_IN_PARAMS; }

	memcpy((char*)vec->data + (index * vec->element_size), data, vec->element_size);

	global_status = VEC_SET_OK;
	return VEC_SET_OK;
}

vector_status vec_print(vector_t* vec) {
	if (vec == NULL || vec->data == NULL) { global_status = VEC_BAD_IN_PARAMS; return VEC_BAD_IN_PARAMS; }
	printf("Vector %p data:\nSize: %zu\nCapacity: %zu\n", (void*)vec, vec->size, vec->capacity);

	global_status = VEC_OK;
	return VEC_OK;
}

void vec_print_status(void) {
	switch (global_status) {
	case(VEC_OK):
		printf("[Vector Status]: VEC_OK\n");
		break;
	case(VEC_BAD_ALLOC):
		printf("[Vector Status]: VEC_BAD_ALLOC\n");
		break;
	case(VEC_BAD_IN_PARAMS):
		printf("[Vector Status]: VEC_BAD_IN_PARAMS\n");
		break;
	case(VEC_MATH_OVERFLOW):
		printf("[Vector Status]: VEC_MATH_OVERFLOW\n");
		break;
	case(VEC_FREE_OK):
		printf("[Vector Status]: VEC_FREE_OK\n");
		break;
	case(VEC_BAD_REALLOC):
		printf("[Vector Status]: VEC_BAD_REALLOC\n");
		break;
	case(VEC_PUSH_ERROR):
		printf("[Vector Status]: VEC_PUSH_ERROR\n");
		break;
	case(VEC_PUSH_OK):
		printf("[Vector Status]: VEC_PUSH_OK\n");
		break;
	case(VEC_SET_OK):
		printf("[Vector Status]: VEC_SET_OK\n");
		break;
	default:
		printf("[Vector Status]: VEC_UNKNOWN\n");
	}
}
