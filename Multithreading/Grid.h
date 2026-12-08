#ifndef GRID_H
#define GRID_H

#include <iostream>
#include <vector>
#include <SDL3/SDL.h>
#include "defines.h"

//SOA Grid for Cells
struct Grid
{
	const uint64_t size = GRID_WIDTH * GRID_HEIGHT;

	std::vector<float> current_states;
	std::vector<float> next_states;

	std::vector<std::vector<std::pair<uint64_t, float>>> neighbors_weights;

	Grid() = default;

	std::vector<Pixel> const& GetPixels() const;
	void UpdatePixels();

	void UpdateCells(float dt);

	void Init();
	void InitAsNoise();

private:
	std::vector<Pixel> pixels;

	const Pixel begin = { 1, 0, 0 };
	const Pixel intermediate = { 1, 1, 0 };
	const Pixel end = { 0, 1, 0 };

	Pixel GetColorFromState(float state) const;

	void InitKernel();

	void InitNeighborsWeights();

	int WrapCoord(int i, int size) { return ((i % size) + size) % size; }
};

#endif