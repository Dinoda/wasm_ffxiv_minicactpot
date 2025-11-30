
#include <iostream>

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
	/*
	int **init = new int[3][3]{

		{1, 0, 0},
		{0, 5, 0},
		{7, 0, 9}
	};
	*/


	//const int *missings = get_missing_digits(grid);

	/*
	for (int i = 0;i < 5;i++) {
		cout << " " << missings[i];
	}
	*
	struct Result result = calculate_result(grid);

	*/
