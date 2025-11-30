#include <map>

#include "score.hpp"

using namespace std;

map<int, int> gains{
	{ 6, 10000 },
	{ 7, 36 },
	{ 8, 720 },
	{ 9, 360 },
	{ 10, 80 },
	{ 11, 252 },
	{ 12, 108 },
	{ 13, 72 },
	{ 14, 54 },
	{ 15, 180 },
	{ 16, 72 },
	{ 17, 180 },
	{ 18, 119 },
	{ 19, 36 },
	{ 20, 306 },
	{ 21, 1080 },
	{ 22, 144 },
	{ 23, 1800 },
	{ 24, 3600 }
};

int get_gain(int score) {
	return gains[score];
}

void display_result(string prefix, int gain) {
	cout << prefix << gain << endl;
}

void display_score(string prefix, int score) {
	cout << prefix << score << ": " << get_gain(score) << endl;
}

