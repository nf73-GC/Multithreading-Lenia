#include "Kernel.h"

int Kernel::influence_range = 0;

std::function<float(float)> Kernel::shell = {};

std::function<float(float, float, float)> Kernel::growth = {};

std::vector<float> Kernel::skeleton = {};

std::vector<std::vector<float>> Kernel::K = {};

float Kernel::ExponentialShell(float r)
{
	//alpha = 4
	return std::exp(4 - (4 / (4 * r * (1 - r))));
};

float Kernel::ExponentialGrowth(float u, float mu, float sigma)
{
	const float umu = u - mu;

	return 2.f * std::exp(-(umu * umu) / (2.f * sigma * sigma)) - 1.f;
};