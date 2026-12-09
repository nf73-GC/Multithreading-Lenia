#include "Grid.h"
#include "PerlinNoise.h"

#include "Morton.h"
#include "Kernel.h"

#include <algorithm>

void Grid::Init()
{
	pixels.resize(GRID_SIZE, Pixel(0, 0, 0));

	InitAsNoise();
	InitKernel();
	InitNeighborsWeights();

	gradient_colors.push_back(Pixel(0.01f, 0, 0.03f)); //Dark purple
	gradient_colors.push_back(Pixel(0, 0, 1)); //Blue
	gradient_colors.push_back(Pixel(0, 1, 1)); //Cyan
	gradient_colors.push_back(Pixel(0, 1, 0)); //Green
	gradient_colors.push_back(Pixel(1, 1, 0)); //Yellow
	gradient_colors.push_back(Pixel(1, 0, 0)); //Red
	gradient_colors.push_back(Pixel(0.1f, 0, 0)); //Dark red
}

Pixel Grid::GetColorFromState(float state) const
{
	if (gradient_colors.empty())
	{
		std::cerr << "No gradient is defined for the pixel colors\n";
		return Pixel();
	}

	const size_t color_count = gradient_colors.size();

	size_t color_idx = state * color_count;
	if (color_idx >= color_count)
		color_idx = color_count - 1;

	size_t color_idx_next = color_idx + 1;

	if (color_idx_next >= color_count)
		color_idx_next = color_idx;

	const Pixel& color = gradient_colors[color_idx];
	const Pixel& next_color = gradient_colors[color_idx_next];

	const float step = 1.f / color_count;

	const float min_ratio = color_idx * step;
	const float max_ratio = (color_idx + 1) * step;

	const float ratio_in_color = (state - min_ratio) / (max_ratio - min_ratio);

	Pixel final_p = color.Add(next_color.Sub(color).Mul(ratio_in_color));

	return  final_p;
}

void Grid::UpdateCells(float dt)
{
	m_scheduler.ExecuteAndWait();
	std::vector<Task> tasks;

	for (int x = 0; x < GRID_WIDTH; x += CHUNK_SIZE)
	{
		for (int y = 0; y < GRID_HEIGHT; y += CHUNK_SIZE)
		{
			tasks.push_back(std::move(Task(&Grid::UpdateCellsChunk,this,dt,x,y)));
		}
	}

	m_scheduler.AddTasks(std::move(tasks));
	m_scheduler.ExecuteAndWait(); // can be execute latter maybe

	//for (size_t y = 0; y < GRID_HEIGHT; ++y)
	//{
	//	for (size_t x = 0; x < GRID_WIDTH; ++x)
	//	{
	//		uint64_t z = Morton::XYToMorton(x, y);
	//
	//		float potential_u = 0.f;
	//		for (const std::pair<uint64_t, float>& pair : neighbors_weights[z])
	//		{
	//			potential_u += current_states[pair.first] * pair.second;
	//		}
	//
	//		next_states[z] = std::clamp( current_states[z] + dt * Kernel::growth(potential_u, MU, SIGMA), 0.f, 1.f);
	//	}
	//}
}

void Grid::UpdateCellsChunk(float dt, int chunkX, int chunkY)
{
	int chunkEndX = chunkX + CHUNK_SIZE;
	int chunkEndY = chunkY + CHUNK_SIZE;

	for (int x = chunkX; x < chunkEndX; x++)
	{
		for (int y = chunkY; y < chunkEndY; y++)
		{
			uint64_t z = Morton::XYToMorton(x, y);

			float potential_u = 0.f;
			for (const std::pair<uint64_t, float>& pair : neighbors_weights[z])
			{
				potential_u += current_states[pair.first] * pair.second;
			}

			next_states[z] = std::clamp(current_states[z] + dt * Kernel::growth(potential_u, MU, SIGMA), 0.f, 1.f);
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
	PerlinNoise::InitTable();

	if(current_states.empty())
		current_states.resize(GRID_SIZE, 0.f);

	for (size_t y = 0; y < GRID_HEIGHT; ++y)
	{
		for (size_t x = 0; x < GRID_WIDTH; ++x)
		{
			uint64_t z = Morton::XYToMorton(x, y);
			current_states[z] = PerlinNoise::Generate(x, y, 0.02f, 8);
		}
	}

	next_states = current_states;
}

void Grid::InitNeighborsWeights()
{ 
	const int R = Kernel::influence_range;
	const int influence_size = 2 * R + 1;
	const int half_infl_size = R + 1;

	neighbors_weights.resize(GRID_SIZE);

	size_t kernel_idx = 0;
	size_t kernel_idy = 0;

	for (size_t y = 0; y < GRID_HEIGHT; ++y)
	{
		for (size_t x = 0; x < GRID_WIDTH; ++x)
		{
			std::vector<std::pair<uint64_t, float>>& nw = neighbors_weights[Morton::XYToMorton(x, y)];
			nw.clear();
			nw.reserve(influence_size * influence_size);

			//n for neighbor
			kernel_idy = 0;
			kernel_idx = 0;

			for (int ny = -R; ny < half_infl_size; ++ny)
			{
				for (int nx = -R; nx < half_infl_size; ++nx)
				{
					uint64_t nz = Morton::XYToMorton(WrapCoord((int)x + nx, GRID_WIDTH), WrapCoord((int)y + ny, GRID_HEIGHT));
		
					float weight = Kernel::K[kernel_idy][kernel_idx];

					if (weight > 1e-8f)
						nw.push_back({ nz, weight });

					kernel_idx++;
				}

				kernel_idy++;
				kernel_idx = 0;
			}
		}
	}
}

std::vector<Pixel> const& Grid::GetPixels() const
{
	return pixels;
}

void Grid::UpdatePixels()
{
	current_states = next_states;

	m_scheduler.ExecuteAndWait();
	std::vector<Task> tasks;

	for (int x = 0; x < GRID_WIDTH; x += CHUNK_SIZE)
	{
		for (int y = 0; y < GRID_HEIGHT; y += CHUNK_SIZE)
		{
			tasks.push_back(std::move(Task(&Grid::UpdatePixelsChunk, this, x, y)));
		}
	}

	m_scheduler.AddTasks(std::move(tasks));
	m_scheduler.ExecuteAndWait();
}

void Grid::UpdatePixelsChunk(int chunkX, int chunkY)
{
	int chunkEndX = chunkX + CHUNK_SIZE;
	int chunkEndY = chunkY + CHUNK_SIZE;

	for (int x = chunkX; x < chunkEndX; x++)
	{
		for (int y = chunkY; y < chunkEndY; y++)
		{
			pixels[y * GRID_WIDTH + x] = GetColorFromState(current_states[Morton::XYToMorton(x, y)]);
		}
	}
}
