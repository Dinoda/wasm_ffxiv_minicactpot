#include <iostream>

#include "result.hpp"

#include "score.hpp"

using namespace std;

void Result::init() {
	for (int i = 0; i < 3; i++) {
		this->rows[i] = 0;
		this->cols[i] = 0;
	}
}

Result::Result(): diag_top_left(0), diag_top_right(0), merge(1) {
	this->init();
}

Result::Result(Grid* grid): diag_top_left(0), diag_top_right(0), merge(1) {
	this->init();

	for (int r = 0;r < grid->get_rows();r++) {
		for (int c = 0;c < grid->get_cols();c++) {
			int cell = grid->get_grid(r, c);
			this->rows[r] += cell;
			this->cols[c] += cell;

			if (r == c) {
				this->diag_top_left += cell;
			}

			if (r + c == 2) {
				this->diag_top_right += cell;
			}
		}
	}
}

Result* Result::score_result() {
	Result* score = new Result();

	for (int i = 0;i < 3;i++) {
		score->rows[i] = get_gain(this->rows[i]);
		score->cols[i] = get_gain(this->cols[i]);
	}

	score->diag_top_left = get_gain(this->diag_top_left);
	score->diag_top_right = get_gain(this->diag_top_right);

	return score;
}

void Result::add(Result* result) {
	for (int i = 0;i < 3;i++) {
		this->rows[i] += result->rows[i];
		this->cols[i] += result->cols[i];
	}

	this->diag_top_left += result->diag_top_left;
	this->diag_top_right += result->diag_top_right;

	this->merge++;
}

void Result::display() {
	cout << "Rows: " << endl;
	display_score("\t1. ", this->rows[0]);
	display_score("\t2. ", this->rows[1]);
	display_score("\t3. ", this->rows[2]);

	cout << "Cols: " << endl;
	display_score("\t1. ", this->cols[0]);
	display_score("\t2. ", this->cols[1]);
	display_score("\t3. ", this->cols[2]);

	cout << "Diagonal Top-left to Bottom-right: " << endl;
	display_score("\t", this->diag_top_left);

	cout << "Diagonal Top-right to Bottom-left: " << endl;
	display_score("\t", this->diag_top_right);
}


void Result::display_by_merge() {
	cout << "Rows: " << endl;
	display_result("\t1. ", this->rows[0] / this->merge);
	display_result("\t2. ", this->rows[1] / this->merge);
	display_result("\t3. ", this->rows[2] / this->merge);

	cout << "Cols: " << endl;
	display_result("\t1. ", this->cols[0] / this->merge);
	display_result("\t2. ", this->cols[1] / this->merge);
	display_result("\t3. ", this->cols[2] / this->merge);

	cout << "Diagonal Top-left to Bottom-right: " << endl;
	display_result("\t", this->diag_top_left / this->merge);

	cout << "Diagonal Top-right to Bottom-left: " << endl;
	display_result("\t", this->diag_top_right / this->merge);
}
