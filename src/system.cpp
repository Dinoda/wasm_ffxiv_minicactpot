#include <iostream>

#include "system.hpp"
#include "debug.hpp"

System::System(int array[], const size_t rows, const size_t cols) {
	this->initial_grid = new Grid(array, rows, cols);
	this->queue = new std::queue<PendingGrid*>;
	this->list = new std::list<Grid*>;
	this->resultGridPair = new std::list<ResultGrid*>;
}

Grid* System::get_initial_grid() {
	return this->initial_grid;
}

int* System::update_missings(int* missings, int length, int idx) {
	int *new_missings = new int[9]{0};
	int pos = 0;

	for (int i = 0;i < 9;i++) {
		if (i != idx) {
			new_missings[pos++] = missings[i];
		}
	}

	return new_missings;
}

void System::display_all() {
	int i = 0;
	std::list<Grid*>::iterator it = this->list->begin();

	for(;it != this->list->end();it++) {
		std::cout << ++i << ":" << std::endl;
		(*it)->display();
		std::cout << std::endl;
	}
}

void System::define_all() {
	PendingGrid* pending = new PendingGrid;

	int *length = new int;

	pending->grid = this->initial_grid->copy();
	pending->missings = this->initial_grid->get_missing_digits(length);
	pending->length = *length;

	this->queue->push(pending);

	while (! this->queue->empty()) {
		PendingGrid* current = this->queue->front();
		this->queue->pop();

		for (int i = 0;i < current->length;i++) {
			Grid* next = current->grid->copy();

			next->insert_at_first_available(current->missings[i]);

			if (current->length == 1) {
				this->list->push_back(next);
			} else {
				pending = new PendingGrid;

				pending->grid = next;
				pending->missings = this->update_missings(
						current->missings, 
						current->length,
						i
						);
				pending->length = current->length - 1;

				this->queue->push(pending);
			}
		}

		delete current;
	}
}

void System::calculate_results() {
	std::list<Grid*>::iterator it = this->list->begin();
	
	for (;it != this->list->end();it++) {
		ResultGrid* rg = new ResultGrid;

		rg->grid = *it;
		rg->result = new Result(rg->grid);

		this->resultGridPair->push_back(rg);
	}
}

void System::get_expectancy() {
	std::list<ResultGrid*>::iterator it = this->resultGridPair->begin();

	Result* expectancy = (*it)->result->score_result();
	(*it)->result->display();
	it++;
	for (;it != this->resultGridPair->end();it++) {
		(*it)->result->display();
		expectancy->add((*it)->result->score_result());
	}

	expectancy->display_by_merge();
}
