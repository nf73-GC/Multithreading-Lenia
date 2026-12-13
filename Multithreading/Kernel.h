#ifndef KERNEL_H
#define KERNEL_H

#include <functional>
#include <vector>

struct Kernel
{
	static int influence_range;

	static std::function<float(float)> shell;
	static std::function<float(float)> growth;

	//define .size() rings with float influence around a cell
	static std::vector<float> skeleton;

	//2D Grid which stores the influence around a Cell
	//[ ][ ][ ]
	//[ ][x][ ]
	//[ ][ ][ ]

	static std::vector<std::vector<float>> K;

	static float mu;
	static float sigma;

	static float inv_2_sigmasigma;
};

#endif