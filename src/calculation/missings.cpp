#include <cstddef>
#include <algorithm>
#include <iterator>

/**
 * Another than a 9 value digits system ? TODO maybe
 */
const int* get_missing_digits(int **grid, const size_t rows, const size_t cols) {
	int digits[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};

	int *missings = new int[5];
	int pos = 0;

	for (int r = 0;r < rows;r++) {
		for (int c = 0;c < cols;c++) {
			digits[grid[r][c] - 1] = 0;
		}
	}

	for (int i = 0;i < 9;i++) {
		if (digits[i]) {
			missings[pos++] = digits[i];
		}
	}

	return missings;
}

const int* update_missings(const int* missings, const int to_remove, const size_t size) {
	int *new_missings = new int[size];
	int pos = 0;

	for (int i = 0;i < size;i++) {
		if (missings[i] != to_remove) {
			new_missings[pos++] = missings[i];
		}
	}

	return new_missings;
}

