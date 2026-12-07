#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <SDL3/SDL.h>
#include <vector>

#include "Grid.h"

class GameManager
{
public:
	static GameManager* Get();

	Grid grid;

private:
	static GameManager* m_inst;
};

#endif