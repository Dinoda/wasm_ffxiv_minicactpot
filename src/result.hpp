#ifndef RESULT_HPP__
#define RESULT_HPP__

#include "grid.hpp"

class Result {
	private:
		int rows[3];
		int cols[3];
		int diag_top_left;
		int diag_top_right;
		int merge;

		void init();

	public:
		Result();
		Result(Grid* grid);
		
		Result* score_result();

		void add(Result* result);

		void display();
		void display_by_merge();
};

struct Result calculate_result(int grid[][3]);

#endif
