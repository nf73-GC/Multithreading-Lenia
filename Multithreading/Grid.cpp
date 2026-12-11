#include "Grid.h"
#include "PerlinNoise.h"

#include "Morton.h"
#include "Kernel.h"

#include "Benchmark.h"

#include <algorithm>

void Grid::Init()
{
	pixelsUpscale.resize(GRID_SIZE * 9, Pixel(0, 0, 0));
	pixels.resize(GRID_SIZE, Pixel(0, 0, 0));

	InitAsNoise();
	InitKernel();
	InitNeighborsWeights();

	gradient_colors.push_back(Pixel(20, 0, 20)); //Dark purple
	gradient_colors.push_back(Pixel(0, 0, 255)); //Blue
	gradient_colors.push_back(Pixel(0, 255, 255)); //Cyan
	gradient_colors.push_back(Pixel(0, 255, 0)); //Green
	gradient_colors.push_back(Pixel(255, 255, 0)); //Yellow
	gradient_colors.push_back(Pixel(255, 0, 0)); //Red
	gradient_colors.push_back(Pixel(100, 0, 0)); //Dark red

	if (gradient_colors.empty())
	{
		std::cerr << "No gradient is defined for the pixel colors\n";
		exit(-1);
	}

	color_count = gradient_colors.size();
	step = 1.f / (float)color_count;

	for (uint32_t x = 0; x < GRID_WIDTH; x += CHUNK_SIZE)
	{
		for (uint32_t y = 0; y < GRID_HEIGHT; y += CHUNK_SIZE)
		{
			m_tasksUpdateCell.push_back(std::move(Task(&Grid::UpdateCellsChunk, this, x, y)));
			m_tasksUpdatePixel.push_back(std::move(Task(&Grid::UpdatePixelsChunk, this, x, y)));
			m_tasksUpscalePixel.push_back(std::move(Task(&Grid::UpscalePixelsChunk, this, x, y)));
		}
	}

	m_cellsByChunk = static_cast<uint64_t>(CHUNK_SIZE * CHUNK_SIZE);

	m_scheduler.SetTasks(&m_tasksUpdateCell, 0);
	m_scheduler.SetTasks(&m_tasksUpdatePixel, 1);
	m_scheduler.SetTasks(&m_tasksUpscalePixel, 2);
}

Pixel Grid::GetColorFromState(float state) const
{
	size_t color_idx = (size_t)(state * color_count);
	if (color_idx >= color_count)
		color_idx = color_count - 1;

	size_t color_idx_next = color_idx + 1;

	if (color_idx_next >= color_count)
		color_idx_next = color_idx;

	const Pixel& color = gradient_colors[color_idx];
	const Pixel& next_color = gradient_colors[color_idx_next];

	const float min_ratio = color_idx * step;
	const float ratio_in_color = (state - min_ratio) / ((color_idx + 1) * step - min_ratio);

	//Final pixel color
	return Pixel::Interpolate(color, next_color, ratio_in_color);
}

void Grid::UpdateCellsChunk(uint32_t chunkX, uint32_t chunkY)
{
	uint64_t zStart = Morton::XYToMorton(chunkX, chunkY);
	uint64_t zEnd = zStart + m_cellsByChunk;

	for (uint64_t z = zStart; z < zEnd; z++)
	{
		size_t count = 0;
		float potential_u = 0.f;

		uint64_t begin_offset = z * neighbors_per_cell_count;
		uint64_t end_offset = (z + 1) * neighbors_per_cell_count;

		for (uint64_t i = begin_offset; i < end_offset; ++i)
		{
			potential_u += current_states[neighbors_ids[i]] * neighbors_weights[count];
			count++;
		}

		next_states[z] = std::clamp(current_states[z] + FIXED_DT * Kernel::ExponentialGrowth(potential_u, MU, SIGMA), 0.f, 1.f);
	}
}

void Grid::InitKernel()
{
	const int R = Kernel::influence_range;
	const int influence_size = 2 * R + 1;
	const int half_infl_size = R + 1;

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
				float result = Kernel::ExponentialShell(r_in_ring) * Kernel::skeleton[ring_idx];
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

	//count for neighbors
	neighbors_weights.clear();

	neighbors_per_cell_count = 0;
	for (int y = 0; y < influence_size; ++y)
	{
		for (int x = 0; x < influence_size; ++x)
		{
			float weight = Kernel::K[y][x];

			if (weight > 1e-8f)
			{
				neighbors_weights.push_back(weight);
				++neighbors_per_cell_count;
			}
		}
	}
}

void Grid::InitAsNoise()
{
	PerlinNoise::InitTable();

	if(current_states.empty())
		current_states.resize(GRID_SIZE, 0.f);

	for (uint32_t y = 0; y < GRID_HEIGHT; ++y)
	{
		for (uint32_t x = 0; x < GRID_WIDTH; ++x)
		{
			uint32_t z = Morton::XYToMorton(x, y);
			current_states[z] = PerlinNoise::Generate((float)x, (float)y, 0.02f, 8);
		}
	}

	next_states = current_states;
}

void Grid::InitNeighborsWeights()
{ 
	const int R = Kernel::influence_range;
	const int influence_size = 2 * R + 1;
	const int half_infl_size = R + 1;

	std::vector<uint32_t>& nw = neighbors_ids;
	nw.reserve(GRID_SIZE * influence_size * influence_size);

	uint32_t x = 0, y = 0;

	size_t kernel_idx = 0;
	size_t kernel_idy = 0;

	for (uint32_t z = 0; z < GRID_SIZE; ++z)
	{
		kernel_idx = 0;
		kernel_idy = 0;

		Morton::MortonToXY(z, &x, &y);

		for (int ny = -R; ny < half_infl_size; ++ny)
		{
			for (int nx = -R; nx < half_infl_size; ++nx)
			{
				uint32_t nz = Morton::XYToMorton(WrapCoord((int)x + nx, GRID_WIDTH), WrapCoord((int)y + ny, GRID_HEIGHT));

				float weight = Kernel::K[kernel_idy][kernel_idx];

				if (weight > 1e-8f)
					nw.push_back(nz);

				kernel_idx++;
			}

			kernel_idy++;
			kernel_idx = 0;
		}
	}
}

void Grid::Update()
{
	m_scheduler.ExecuteAndWait(); 
	std::swap(current_states, next_states);
}

std::vector<Pixel> const& Grid::GetPixels() const
{
	return pixels;
}

std::vector<Pixel> const& Grid::GetPixelsUpscale() const
{
	return pixelsUpscale;
}

void Grid::UpdatePixelsChunk(uint32_t chunkX, uint32_t chunkY)
{
	uint32_t chunkEndX = chunkX + CHUNK_SIZE;
	uint32_t chunkEndY = chunkY + CHUNK_SIZE;

	for (uint32_t x = chunkX; x < chunkEndX; ++x)
	{
		for (uint32_t y = chunkY; y < chunkEndY; ++y)
		{
			pixels[y * GRID_WIDTH + x] = GetColorFromState(current_states[Morton::XYToMorton(x, y)]);
		}
	}
}

void Grid::UpscalePixelsChunk(uint32_t chunkX, uint32_t chunkY)
{
	uint32_t chunkEndX = chunkX + CHUNK_SIZE;
	uint32_t chunkEndY = chunkY + CHUNK_SIZE;

	Pixel self;

	uint32_t upscaledGridWidth = GRID_WIDTH * 3;

	for (uint32_t x = chunkX; x < chunkEndX; ++x)
	{
		uint32_t xUpscale = x * 3 + 1;

		for (uint32_t y = chunkY; y < chunkEndY; ++y)
		{
			uint32_t yUpscale = y * 3 + 1;
			self = pixels[y * GRID_WIDTH + x];

			for (int i = -1; i <= 1; i++)
			{
				for (int j = -1; j <= 1; j++)
				{
					if (i == 0 && j == 0)
					{
						pixelsUpscale[yUpscale * upscaledGridWidth + xUpscale] = self;
						continue;
					}
					int neighborY = y + i;
					int neighborX = x + j;
					if (neighborX == GRID_HEIGHT)
					{
						neighborX = 0;
						neighborY++;
					}
					if (neighborX == -1)
					{
						neighborX = GRID_HEIGHT - 1;
					}

					if (neighborY == GRID_WIDTH)
					{
						neighborY = 0;
					}
					if (neighborY == -1)
					{
						neighborY = GRID_WIDTH - 1;
					}

					pixelsUpscale[(yUpscale + i) * upscaledGridWidth + (xUpscale + j)] = Pixel::Interpolate(self, pixels[neighborY * GRID_WIDTH + neighborX]);
				}
			}
		}
	}
}
