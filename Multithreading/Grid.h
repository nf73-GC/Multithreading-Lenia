#ifndef GRID_H
#define GRID_H

#include <iostream>
#include <vector>
#include <SDL3/SDL.h>
#include "defines.h"
#include "Pixel.h"
#include "TaskScheduler.h"

//SOA Grid for Cells
struct Grid
{
public:
	const uint64_t size = GRID_WIDTH * GRID_HEIGHT;

	std::vector<float> current_states;
	std::vector<float> next_states;

	std::vector<uint32_t> neighbors_ids;
	std::vector<float> neighbors_weights;

	size_t neighbors_per_cell_count = 0;

public:
	Grid() = default;

	void Update();

	std::vector<Pixel> const& GetPixels() const;
	std::vector<Pixel> const& GetPixelsUpscale() const;

	void UpdatePixelsChunk(uint32_t chunkX, uint32_t chunkY);
	void UpscalePixelsChunk(uint32_t chunkX, uint32_t chunkY);
	void UpdateCellsChunk(uint32_t chunkX, uint32_t chunkY);

	void Init(); 
	void InitAsNoise();

private:
	std::vector<Pixel> pixels;
	std::vector<Pixel> pixelsUpscale;

	std::vector<Pixel> gradient_colors;
	size_t color_count = 0;
	float step = 0;

	TaskScheduler m_scheduler;

	std::vector<Task> m_tasksUpdateCell;
	std::vector<Task> m_tasksUpdatePixel;
	std::vector<Task> m_tasksUpscalePixel;

	uint64_t m_cellsByChunk;

private:
	Pixel GetColorFromState(float state) const;

	void InitKernel();
	void InitNeighborsWeights();
	int WrapCoord(int i, int size) { return ((i % size) + size) % size; }
};

#endif