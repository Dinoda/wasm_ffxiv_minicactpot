#include <iostream>
#include <emscripten/emscripten.h>

#include "system.hpp"
#include "debug.hpp"

int main() {
	int array[] = {
			0, 1, 8, 
			0, 2, 0,
			0, 9, 0
	};
	System *system = new System(
			array, 
			3, 
			3
			);
		
	system->define_all();

	system->calculate_results();

	system->get_expectancy();

	return 0;
}

#ifdef __cplusplus
#define EXTERN extern "C"
#else
#define EXTERN
#endif

EXTERN EMSCRIPTEN_KEEPALIVE void myFunction(int *arg, int length, int *result) {
	printf("myFunction Called\n");
	printf("Length: %d\n", length);
	for (int i = 0; i < length;i++) {
		printf("Received: [%d] %d\n", i, arg[i]);
	}

	result[0] = 6969;
	result[1] = 1342;
	result[2] = 42069;
}
