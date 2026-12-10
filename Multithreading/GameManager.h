#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <SDL3/SDL.h>
#include <vector>

#include "Grid.h"
#include "Kernel.h"
#include <stdint.h>

class GameManager
{
public:
	Grid grid;
	SDL_FRect plane;

public:
	GameManager();

	static GameManager* Get();

	void Run();

private:
	bool isRunning = true;
	float dt = 0.f;
	SDL_Window* window;
	SDL_Renderer* renderer;
	SDL_Texture* texture;
	SDL_Event event;

	static GameManager* m_inst;

	//when zoom in or out, this amount will be added or removed from the rect
	int size_add = 10;
	float move_speed = 10.f;

private:
	void MainLoop();

	int Init();

	void HandleEvent(const SDL_Event& event);
	void Update(float dt);

	void Draw();

	void UnInit();
};

#endif