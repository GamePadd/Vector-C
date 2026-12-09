#include "vector.h"
#include "def.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct vector_t {
	void* data;
	size_t size; //Current elements count
	size_t capacity; //All size with buffer
	size_t element_size; //Size of 1 element
} vector_t;

vector_t* vec_create(size_t initial_capacity, size_t element_size) {
	if (element_size == 0) { return NULL; }

	if (initial_capacity == 0) { 
		DEBUG_PRINT("[Vector Warning]: Init capacity is 0: set to 5.\n");
		initial_capacity = 5; 
	}
	
	vector_t *vec = malloc(sizeof(*vec));
	if (vec == NULL) {
		DEBUG_PRINT("[Vector Error]: Bad struct alloc. Returing\n");
		return NULL; 
	} 

	if (initial_capacity > SIZE_MAX / element_size) {
		DEBUG_PRINT("[Vector Error]: Init capacity operation is > SIZE_MAX. Returning\n");
		free(vec);
		return NULL;
	}
	
	vec->data = malloc(element_size * initial_capacity);
	if(vec->data == NULL) {
		DEBUG_PRINT("[Vector Error]: Bad data alloc. Returing\n");
		free(vec);
		return NULL;
	}
	
	vec->size = 0;
	vec->capacity = initial_capacity;
	vec->element_size = element_size;
	
	DEBUG_PRINT("[Vector]: Vector %p successfully created!\n", (void*)vec);
	return vec;
}

void vec_destroy(vector_t* vec) {
	if (vec == NULL) {
		DEBUG_PRINT("[Vector Warning]: Can't destroy, vector is NULL\n");
		return; 
	}
	
	if (vec->data != NULL) { 
		free(vec->data); 
	}
	
	free(vec);
	DEBUG_PRINT("[Vector]: Vector free successful\n");
}

static int vec_capacity_mul(vector_t* vec, size_t multiplier) {
	if (vec == NULL || vec->data == NULL) {
		DEBUG_PRINT("[Vector Error]: can't change vector capacity, vec is null\n");
		return -1;
	}

	if (multiplier == 0) {
		multiplier = 2;
		DEBUG_PRINT("[Vector Warning]: Realloc multiplier is 0: set to 2.\n");
	}

	if (vec->capacity == 0) {
		vec->capacity = 1;
	}

	if (multiplier > SIZE_MAX / vec->capacity) {
		DEBUG_PRINT("[Vector Error]: Realloc capacity operation is > SIZE_MAX. Returning\n");
		return -1;
	}

	size_t new_capacity = vec->capacity * multiplier;

	if (new_capacity > SIZE_MAX / vec->element_size) { return -1; }

	void *vec_temp_realloc = realloc((void*)vec->data, new_capacity * vec->element_size);
	if (vec_temp_realloc == NULL) {
		DEBUG_PRINT("[Vector Error]: Realloc bad alloc\n");
		return -1;
	}

	vec->data = vec_temp_realloc;
	vec->capacity = new_capacity;

	DEBUG_PRINT("[Vector]: %p Realloc sucessful, new capacity is %zu\n", (void*)vec, new_capacity);
	return 0;
}

int vec_push(vector_t *vec, void *value) {
	if (vec == NULL || vec->data == NULL) { return -1; }
	if (vec->size >= vec->capacity) {
		if (vec_capacity_mul(vec, 2) == -1) {
			DEBUG_PRINT("[Vector Error]: can't push new element to vector %p, returning\n", (void*)vec);
			return -1;
		}
	}

	//*(vec->data + vec->size++) = value; //Показываю наглядно что указатели и как тут всё для себя
	memcpy((char*)vec->data+((vec->size++) * vec->element_size), value, vec->element_size);
	//DEBUG_PRINT("[Vector]: Vector push sucessful\n");
	return 0;
}

int vec_pop(vector_t* vec, void *out) {
	if (vec == NULL || vec->data == NULL || vec->size == 0 || out == NULL) { return -1; }

	//*out = *(vec->data + (vec->size--) - 1);
	memcpy(out, (char*)vec->data + (((vec->size--) - 1) * vec->element_size), vec->element_size);
	return 0;
}

int vec_get(vector_t* vec, int index, void* out) {
	if (vec == NULL || vec->data == NULL || out == NULL || vec->size == 0 ) { return -1; }
	if (index < 0 || index > vec->size - 1) { return -1; }
	memcpy(out, (char*)vec->data + (index * vec->element_size), vec->element_size);
	return 0;
}

int vec_set(vector_t* vec, int index) {
	if (vec == NULL) { 
		return -1; 
	}
}

void vec_print(vector_t* vec) {
	if (vec == NULL || vec->data == NULL) {
		DEBUG_PRINT("[Vector Error]: can't print vec data, vec is null\n");
		return;
	}

	printf("Vector %p data:\nSize: %zu\nCapacity: %zu\n", (void*)vec, vec->size, vec->capacity);
	
	/*for (size_t i = 0; i < vec->size; i++) {
		if (i % 10 == 0) { printf("\n"); }
		printf("%d ", *(vec->data + i));
	}*/

	//printf("\n");
}
