#include "Kernel.h"

int Kernel::influence_range = 0;

std::function<float(float)> Kernel::shell = {};

std::function<float(float, float, float)> Kernel::growth = {};

std::vector<float> Kernel::skeleton = {};

std::vector<std::vector<float>> Kernel::K = {};
