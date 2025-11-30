#include "grid_list.hpp"

/**
 * TODO if I want to get further: Dynamic availabilities array
 */

GridList::GridList() {
	this->first = this->last = NULL;
	this->length = 0;
}

Grid* GridList::append(Grid* grid) {
	GridElement* elem = new GridElement(grid)

	this->last->next = elem;
	this->last = elem;
	this->length++;

	return grid;
}

Grid* GridList::remove(Grid* grid) {
	GridElement* elem = this->first;
	GridElement* prev = NULL;

	while (elem && grid != elem->grid) {
		prev = elem;
		elem = elem->next;
	}

	if (elem) {
		if (elem == this->last) {
			prev->next = NULL;
			this->last = prev;
		} else if (elem == this->first) {
			this->first = elem->next;
		} else {
			prev->next = elem->next;
		}

		this->length--;
	}

	return elem->grid;
}

Grid* GridList::first() {
	return this->first->grid;
}

Grid* GridList::shift() {
	if (this->first) {
		GridElement* elem = this->first;

		this->first = this->first->next;
		this->length--;

		return elem->grid;
	}

	return NULL;
}







GridElement::GridElement(Grid* grid): grid(grid) {}
