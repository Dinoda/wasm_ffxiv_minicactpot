#ifndef CALCULATION_MISSINGS_HPP__
#define CALCULATION_MISSINGS_HPP__

const int* update_missings(const int* missings, const int to_remove, const size_t size);
const int* get_missing_digits(int **grid, const size_t rows, const size_t cols);

#endif
