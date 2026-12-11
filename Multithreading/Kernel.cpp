#include "Kernel.h"

int Kernel::influence_range = 0;

std::vector<float> Kernel::skeleton = {};

std::function<float(float)> Kernel::shell = {};
std::function<float(float)> Kernel::growth = {};

std::vector<std::vector<float>> Kernel::K = {};
