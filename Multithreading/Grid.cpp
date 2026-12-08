#include "Grid.h"
#include "PerlinNoise.h"

#include "Morton.h"
#include "Kernel.h"

#include <algorithm>

void Grid::Init()
{
	InitAsNoise();

	InitKernel();

	pixels.resize(GRID_SIZE, Pixel(0, 0, 0));
}

Pixel Grid::GetColorFromState(float state) const
{
	Pixel final_p;

	if (state < 0.5f)
	{
		final_p = intermediate - begin;
		final_p = begin + (Pixel(intermediate - begin) * float(state * 2.f));
	}
	else
		final_p = intermediate + (Pixel(end - intermediate) * float((state - 0.5f) * 2.f));

	return  final_p;
}

void Grid::UpdateCells(float dt)
{
	const int R = Kernel::influence_range;
	if (R <= 0)
		throw std::exception("Kernel::influence_range must be > 0 !");

	const int influence_size = 2 * R + 1;

	const int half_infl_size = R + 1;

	size_t kernel_idx = 0;
	size_t kernel_idy = 0;

	for (size_t y = 0; y < GRID_HEIGHT; ++y)
	{
		for (size_t x = 0; x < GRID_WIDTH; ++x)
		{
			float potential_u = 0.f;

			//n for neighbor
			kernel_idy = 0;
			for (int ny = -R; ny < half_infl_size; ++ny)
			{
				for (int nx = -R; nx < half_infl_size; ++nx)
				{
					if (!IsInTab(x + nx, y + ny))
						continue;

					uint64_t nz = Morton::xy_to_morton(x + nx, y + ny);

					potential_u += next_states[nz] * Kernel::K[kernel_idy][kernel_idx];

					kernel_idx++;
				}

				kernel_idy++;
				kernel_idx = 0;
			}

			uint64_t z = Morton::xy_to_morton(x, y);
			next_states[z] = std::clamp( current_states[z] + Kernel::growth(potential_u, MU, SIGMA), 0.f, 1.f);
		}
	}
}

void Grid::InitKernel()
{
	const int R = Kernel::influence_range;
	const int ringsCount = (int)Kernel::skeleton.size();

	if (R <= 0)
		throw std::exception("Kernel::influence_range must be > 0 !");

	if (ringsCount == 0)
		throw std::exception("Kernel::skeleton must have at least 1 ring !");

	const int size = 2*R + 1;

	std::vector<float> row;
	row.resize(size);
	Kernel::K.resize(size, row);

	size_t cx = (size_t)R;
	size_t cy = cx;

	float sum = 0;
	float step = 1.f / (float)ringsCount;

	for (size_t y = 0; y < size; ++y)
	{
		for (size_t x = 0; x < size; ++x)
		{
			float dx = (float)x - (float)cx;
			float dy = (float)y - (float)cy;

			float dist = sqrtf(dx*dx + dy*dy);
			float r = dist / (float)R;

			int ring_idx = static_cast<int>(r*ringsCount);

			if (ring_idx >= ringsCount)
				ring_idx = ringsCount - 1;

			float r_min = ring_idx * step;
			float r_max = (ring_idx + 1) * step;

			float r_in_ring = (r - r_min) / (r_max - r_min);

			if (r_in_ring > 1.f)
				Kernel::K[y][x] = 0.f;
			else
			{
				float result = Kernel::shell(r_in_ring) * Kernel::skeleton[ring_idx];
				Kernel::K[y][x] = result;
				sum += result;
			}
		}
	}

	//Normalisation
	if (sum == 0)
		return;

	for (size_t y = 0; y < size; ++y)
	{
		for (size_t x = 0; x < size; ++x)
		{
			Kernel::K[y][x] /= sum;
		}
	}
}

void Grid::InitAsNoise()
{
	current_states.resize(GRID_SIZE, 0.f);

	for (size_t y = 0; y < GRID_HEIGHT; ++y)
	{
		for (size_t x = 0; x < GRID_WIDTH; ++x)
		{
			uint64_t z = Morton::xy_to_morton(x, y);
			current_states[z] = PerlinNoise::Generate(x, y, 0.02f, 8);
		}
	}

	next_states = current_states;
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

bool Grid::IsInTab(uint64_t morton_value) const
{
	return morton_value > 0 && morton_value < GRID_SIZE;
}

bool Grid::IsInTab(int x, int y) const
{
	if (x < 0 || x > GRID_WIDTH)
		return false;

	if (y < 0 || y > GRID_HEIGHT)
		return false;

	return true;
}