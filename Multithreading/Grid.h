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

	std::vector<Pixel> const& GetPixels() const;
	void UpdatePixels();

	Grid() = default;

	void Init();
private:
	std::vector<Pixel> pixels;

	const Pixel begin = { 1, 0, 0 };
	const Pixel intermediate = { 1, 1, 0 };
	const Pixel end = { 0, 1, 0 };

	Pixel GetColorFromState(float state) const;

	void UpdateCells(float dt);

	void InitKernel();
	void InitAsNoise();

	bool IsInTab(uint64_t morton_value) const;
	bool IsInTab(int x, int y) const;
};

#endif