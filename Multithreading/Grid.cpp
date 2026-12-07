#include "Grid.h"
#include "PerlinNoise.h"

#include "Morton.h"

Grid::Grid()
{
	const size_t size = GRID_WIDTH * GRID_HEIGHT;

	current_states.resize(size, 0.f);

	for (size_t y = 0; y < GRID_HEIGHT; ++y)
	{
		for (size_t x = 0; x < GRID_WIDTH; ++x)
		{
			uint64_t z = Morton::xy_to_morton(x, y);
			current_states[z] = PerlinNoise::Generate(x, y, 0.02f, 8);
		}
	}

	next_states.resize(size, 0.f);

	neighbors_data.resize(size);

	pixels.resize(size, Pixel(0, 0, 0));
}

Pixel Grid::GetColorFromState(float state) const
{
	Pixel final_p = {};

	if (state < 0.5f)
	{
		final_p = intermediate - begin;

		final_p = begin + (Pixel(intermediate - begin) * float(state * 2.f));
	}
	else
	{
		final_p = intermediate + (Pixel(end - intermediate) * float((state - 0.5f) * 2.f));
	}

	return  final_p;
}

std::vector<Pixel> const& Grid::GetPixels() const
{
	return pixels;
}

void Grid::UpdatePixels()
{
	for (size_t y = 0; y < GRID_HEIGHT; ++y)
	{
		for (size_t x = 0; x < GRID_WIDTH; ++x)
		{
			pixels[y*GRID_WIDTH + x] = GetColorFromState(current_states[Morton::xy_to_morton(x, y)]);
		}
	}
}

