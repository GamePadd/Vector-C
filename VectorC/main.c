// Just fun project. !!! DON'T USE THIS SHIT !!!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "vector.h"

typedef struct {
	int num;
	char ch;
} test_t;

int main(void) {
	srand(time(NULL));
	vector_t* vec = NULL;
	vec_create(5, sizeof(test_t), &vec);
	vec_print_status();

	if (vec == NULL) { return -1; }

	test_t st = { 25, 'A' };

	for (size_t i = 0; i < 50; i++) {
		vec_push(vec, &st);
		vec_print_status();
	}
	vec_print(vec);

	test_t xd;
	vec_pop(vec, &xd);
	printf("popped item: %d, %c\n", xd.num, xd.ch);
	vec_print(vec);
	vec_print_status();
	vec_get(vec, 4, &xd);
	printf("get index item: %d, %c\n", xd.num, xd.ch);

	vec_destroy(vec);
	vec_print_status();
	return 0;
}
