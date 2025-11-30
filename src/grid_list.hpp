#ifndef GRID_LIST_HPP__
#define GRID_LIST_HPP__

class GridList {
	private:
		GridElement *first;
		GridElement *last;
		size_t length;

	public:
		GridList();

		Grid* append(Grid* grid);
		Grid* remove(Grid* grid);

		Grid* first();
		Grid* shift();
};

class GridElement {
	friend class GridList;

	private: 
		Grid* grid;
		GridElement* next;

		GridElement(Grid* grid);
};

#endif
