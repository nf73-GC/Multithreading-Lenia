#include "Kernel.h"

std::function<float(float)> Kernel::shell = [&](float r) -> float
	{
		return std::exp(2.f - (2.f / (4.f * r * (1.f - r))));
	};

std::function<float(float)> Kernel::growth = [&](float u) -> float
	{
		const float umu = u - mu;

		return -1.f + 2.f * std::exp(-(umu * umu) * inv_2_sigmasigma);
	};

std::vector<std::vector<float>> Kernel::K = {};

int Kernel::influence_range = 8;
std::vector<float> Kernel::skeleton = { 1.f };

float Kernel::mu = 0.13f;
float Kernel::sigma = 0.013f;

float Kernel::inv_2_sigmasigma = 1.f / (2.f * sigma * sigma);