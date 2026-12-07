#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <SDL3/SDL.h>
#include <vector>

class GameManager
{
public:
	static GameManager* Get();

private:
	static GameManager* m_inst;
};

#endif