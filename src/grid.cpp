#include <iostream>

#include "grid.hpp"
#include "debug.hpp"

// PRIVATE //
// ======= //

/**
 * @internal
 */
void Grid::init_grid() {
	this->grid = new int*[this->rows];

	for (int i = 0;i < this->rows;i++) {
		this->grid[i] = new int[this->cols];
	}
}

// PUBLIC //
// ====== //

// Constructors //
// ------------ //
Grid::Grid(const size_t rows, const size_t cols): rows(rows), cols(cols) {
	this->init_grid();
}

Grid::Grid(int array[], const size_t rows, const size_t cols): rows(rows), cols(cols) {
	this->init_grid();

	for (int i = 0;i < rows * cols;i++) {
		this->grid[i / cols][i % cols] = array[i];
	}
}

// Specific Constructor //
// -------------------- //
Grid* Grid::copy() {
	Grid *grid = new Grid(this->rows, this->cols);

	for (int r = 0; r < this->rows;r++) {
		for (int c = 0; c < this->cols; c++) {
			grid->grid[r][c] = this->grid[r][c];
		}
	}

	return grid;
}

// General Mutators //
// ---------------- //
void Grid::update(const int row, const int col, const int value) {
	this->grid[row][col] = value;
}

void Grid::insert_at_first_available(const int value) {
	for (int r = 0;r < this->rows;r++) {
		for (int c = 0;c < this->cols;c++) {
			if (this->grid[r][c] == 0) {
				this->update(r, c, value);
				return;
			}
		}
	}
}

// General Accessors //
// ----------------- //

int Grid::get_grid(const size_t r, const size_t c) {
	return this->grid[r][c];
}

size_t Grid::get_rows() {
	return this->rows;
}

size_t Grid::get_cols() {
	return this->cols;
}

bool Grid::is_valid() {
	for (int r = 0;r < this->rows;r++) {
		for (int c = 0;c < this->cols;c++) {
			if (this->grid[r][c] <= 0) {
				return false;
			}
		}
	}

	return true;
}

void Grid::display() {
	for (int r = 0; r < this->rows;r++) {
		for (int c = 0; c < this->cols;c++) {
			std::cout << this->grid[r][c];
		}

		std::cout << std::endl;
	}
}

// Specific Accessors //
// ------------------ //
int* Grid::get_missing_digits(int *length) {
	bool digits[9]{true, true, true, true, true, true, true, true, true};

	for (int r = 0;r < this->rows;r++) {
		for (int c = 0;c < this->cols;c++) {
			if (this->grid[r][c]) {
				digits[this->grid[r][c] - 1] = false;
			}
		}
	}

	int* missings = new int[9]{0, 0, 0, 0, 0, 0, 0, 0, 0};
	int pos = 0;

	for (int i = 0;i < 9;i++) {
		if (digits[i]) {
			missings[pos++] = i + 1;
		}
	}

	*length = pos;

	return missings;
}
