#include <iostream>
#include <SDL3/SDL.h>
#include <vector>

#include "GameManager.h"
#include "defines.h"
#include "PerlinNoise.h"
#include "TaskScheduler.h"
#include "Pixel.h"

#include <chrono>

int main()
{
	GameManager::Get()->Run();

	return 0;
}
