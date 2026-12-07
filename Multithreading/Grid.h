#ifndef GRID_H
#define GRID_H

#include <iostream>
#include <vector>

//SOA Grid for Cells
struct Grid
{
	std::vector<float> current_states;
	std::vector<float> next_states;

	//neighbors with distance from current with index toward the cell
	std::vector<std::vector<std::pair<float, uint64_t>>> neighbors_data;
};

#endif