#ifndef GRID_H
#define GRID_H

#include <iostream>
#include <vector>
#include <SDL3/SDL.h>
#include "defines.h"
#include "Pixel.h"
#include "TaskScheduler.h"
#include "GrowthTable.h"

//SOA Grid for Cells
struct Grid
{
public:
	const uint64_t size = GRID_WIDTH * GRID_HEIGHT;

	std::vector<float> draw_values;
	std::vector<float> current_states;
	std::vector<float> next_states;

	std::vector<uint32_t> neighbors_ids;
	std::vector<float> neighbors_weights;

	size_t neighbors_per_cell_count = 0;
	float fixed_dt = 0.f;

	bool hasPainted;
	bool isPainting;
	float brushIntensity;
	float brushSize;

	bool isPaused = false;
public:
	Grid() = default;

	void Update();

	std::vector<Pixel> const& GetPixels() const;
	void UpdatePixelsChunk(uint32_t chunkX, uint32_t chunkY);
	void UpdateCellsChunk(uint32_t chunkX, uint32_t chunkY);

	void Init(); 
	void InitAsNoise(bool perlin = true);
	void Clear();

	void SetDrawValues(uint16_t _x, uint16_t _y);

	void UpdateKernel(bool kernel, bool neighbor, bool growth);

private:
	std::vector<Pixel> pixels;
	std::vector<Pixel> gradient_colors;
	size_t color_count = 0;
	float step = 0;

	TaskScheduler m_scheduler;

	std::vector<Task> m_tasksUpdateCell;
	std::vector<Task> m_tasksUpdatePixel;

	GrowthTable tableGrowth;

	uint64_t m_cellsByChunk;

private:
	Pixel GetColorFromState(float state) const;

	void InitKernel();
	void InitNeighborsWeights();
	int WrapCoord(int i, int size) { return ((i % size) + size) % size; }
};

#endif