#ifndef ROLLING_HPP__
#define ROLLING_HPP__

#include <cstddef>

class Grid {
	private:
		int** grid;
		const size_t rows;
		const size_t cols;

		void init_grid();

	public: 
		Grid(const size_t rows, const size_t cols);
		Grid(int array[], const size_t rows, const size_t cols);

		// Specific Constructor //
		Grid* copy();
	
		// General Mutators //
		void update(const int row, const int col, const int value);
		void insert_at_first_available(const int value);

		// General Accessors //
		int get_grid(const size_t r, const size_t c);
		size_t get_rows();
		size_t get_cols();
		bool is_valid();
		void display();
	
		// Specific Accessors //
		int* get_missing_digits(int *length);
};

#endif

