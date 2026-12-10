// Just fun project. !!! DON'T USE THIS SHIT !!!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "vector.h"

typedef struct {
	int num;
	char ch;
} test_t;

void test_print_vec(vector_t *vec) {
	printf("Vector %p data:\n", (void*)vec);

	for (size_t i = 0; i < vec_get_size(vec); ++i) {
		test_t element;
		vec_get(vec, i, &element);
		printf("#%zu: num: %d, ch: %c\n", i, element.num, element.ch);
	}
}

int main(void) {
	srand(time(NULL));
	vector_t* vec = NULL;
	vec_create(5, sizeof(test_t), &vec);
	//printf("%d", global_status);
	vec_print_status();

	if (vec == NULL) { return -1; }

	test_t st = { 25, 'A' };
	test_t st_to_set = { 512, 'C' };

	for (size_t i = 0; i < 50; i++) {
		vec_push(vec, &st);
		vec_print_status();
	}

	vec_print(vec);

	//pop test 
	test_t xd;
	vec_pop(vec, &xd);
	printf("popped item: %d, %c\n\n", xd.num, xd.ch);
	vec_print(vec);
	vec_print_status();

	//get test
	vec_get(vec, 4, &xd);
	printf("get index item: %d, %c\n\n", xd.num, xd.ch);

	//set test

	vec_get(vec, 6, &xd);
	printf("get 6 item before set: %d, %c\n", xd.num, xd.ch);

	vec_set(vec, 6, &st_to_set);

	vec_get(vec, 6, &xd);
	printf("get 6 item after set: %d, %c\n", xd.num, xd.ch);

	test_print_vec(vec);

	vec_destroy(vec);
	vec_print_status();
	return global_status;
}
