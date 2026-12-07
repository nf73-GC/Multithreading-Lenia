#ifndef GRID_H
#define GRID_H

#include <iostream>
#include <vector>
#include <SDL3/SDL.h>
#include "defines.h"

//SOA Grid for Cells
struct Grid
{
	std::vector<float> current_states;
	std::vector<float> next_states;

	//neighbors with distance from current with index toward the cell
	std::vector<std::vector<std::pair<float, uint64_t>>> neighbors_data;

	std::vector<Pixel> const& GetPixels() const;
	void UpdatePixels();

	Grid();

private:
	std::vector<Pixel> pixels;

	const Pixel begin = { 1, 0, 0 };
	const Pixel intermediate = { 1, 1, 0 };
	const Pixel end = { 0, 1, 0 };

	Pixel GetColorFromState(float state) const;
};

#endif