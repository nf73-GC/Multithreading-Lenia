#ifndef KERNEL_H
#define KERNEL_H

#include <functional>
#include <vector>

struct Kernel
{
	static int influence_range;

	static std::function<float(float)> shell;

	//params -> u = var, mu, sigma
	static std::function<float(float, float, float)> growth;

	static float ExponentialShell(float r);
	static float ExponentialGrowth(float u, float mu, float sigma);

	//define .size() rings with float influence around a cell
	static std::vector<float> skeleton;


	//2D Grid which stores the influence around a Cell
	//[ ][ ][ ]
	//[ ][x][ ]
	//[ ][ ][ ]

	static std::vector<std::vector<float>> K;
};

#endif