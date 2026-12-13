#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <SDL3/SDL.h>
#include <vector>

#include "Kernel.h"
#include <stdint.h>
#include <string>

struct Grid;

class GameManager
{
public:
	Grid* grid = nullptr;
	SDL_FRect plane;

public:
	GameManager();

	static GameManager* Get();

	void Run();

private:
	bool isRunning = true;
	float dt = 0.f;
	float fixed_dt = 1.f / 10.f;

	SDL_Window* window;
	SDL_Renderer* renderer;
	SDL_Texture* texture;
	SDL_Event event;

	static GameManager* m_inst;

	//when zoom in or out, this amount will be added or removed from the rect
	int size_add = 20;
	float move_speed = 200.f;

	int zoom_factor = 1;
	int moveX = 0, moveY = 0;

	std::string window_name = "";
	float delay_name = 1.f;

private:
	void MainLoop();

	int Init();

	void HandleEvent(const SDL_Event& event);
	void Update();

	void Draw();

	void HandleKeyPressed();

	void UnInit();

	bool HandleSimulationParams(const bool* keystate);
	bool HandleSimulationParams(SDL_Keycode key);

	void HandleMovements(const bool* keystate);

	void DisplayData();
};

#endif