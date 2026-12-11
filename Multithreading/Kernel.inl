#include "Kernel.h"
#include "defines.h"

inline float Kernel::ExponentialShell(float r)
{
	//alpha = 4
	return std::exp(4.f - (4.f / (4.f * r * (1.f - r))));
};

inline float Kernel::ExponentialGrowth(float u, float mu, float sigma)
{
	const float umu = u - mu;

	return -1.f + 2.f * std::exp(-(umu * umu) * INV_TWO_SIGMASIGMA);
};