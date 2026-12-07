#ifndef KERNEL_H
#define KERNEL_H

struct Kernel
{
	float influence_range = 0;

	float GetIntensityFromDist(float dist);
};

#endif