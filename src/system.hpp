#ifndef SYSTEM_HPP__
#define SYSTEM_HPP__

#include <list>
#include <queue>

#include "grid.hpp"
#include "result.hpp"

struct PendingGrid {
	Grid* grid;
	int* missings;
	int length;
};

struct ResultGrid {
	Grid* grid;
	Result* result;
};

class System {
	private: 
		Grid* initial_grid;
		std::queue<PendingGrid*>* queue;
		std::list<Grid*>* list;
		std::list<ResultGrid*>* resultGridPair;

	public:
		System(int array[], const size_t rows, const size_t cols);
		Grid* get_initial_grid();
		int* update_missings(int* missings, int length, int idx);
		void define_all();
		void display_all();

		void calculate_results();
		void get_expectancy();
};

#endif
