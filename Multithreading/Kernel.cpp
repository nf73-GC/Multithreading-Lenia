#include "Kernel.h"

std::vector<std::vector<float>> Kernel::K = {};

int Kernel::influence_range = 8;
std::vector<float> Kernel::skeleton = { 1.f };

float Kernel::mu = 0.13f;
float Kernel::sigma = 0.013f;

float Kernel::inv_2_sigmasigma = 1.f / (2.f * sigma * sigma);

lua_State* Kernel::luaState = luaL_newstate();

const char* Kernel::growthLua = R"(
	function add_2_numbers(u, mu, sigma)
		inv_2_sigmasigma = 1.0 / (2.0 * sigma * sigma)
		umu = u - mu
		return 1.0 + 2.0 * math.exp(-(umu * umu) * inv_2_sigmasigma)
	end
)";
const char* Kernel::shellLua = R"(
	function add_2_numbers(r)
		return math.exp(2.0 - (2.0 / ( 4.0 * r * (1.0 - r))))
	end
)";

float Kernel::Growth(float u)
{
	const float umu = u - mu;
	return -1.f + 2.f * std::exp(-(umu * umu) * inv_2_sigmasigma);
}

float Kernel::Shell(float r)
{
	return std::exp(2.f - (2.f / (4.f * r * (1.f - r))));
}
