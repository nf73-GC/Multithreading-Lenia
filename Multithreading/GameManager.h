#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <vector>

#include "Kernel.h"
#include <stdint.h>
#include <string>

class GamePanel;

struct GUISlider;

struct Grid;

class GameManager
{
public:
	Grid* grid = nullptr;
	SDL_FRect plane;
	float mouseX = 0, mouseY = 0;
	bool mouse_pressed = false;
	bool mouse_pressed_once = false;

	TTF_TextEngine* text_engine = nullptr;

	TTF_Font* font = nullptr;
	TTF_Font* minifont = nullptr;

	SDL_Texture* circle_tex = nullptr;

	GamePanel* game_panel = nullptr;

public:
	GameManager();
	~GameManager();

	static GameManager* Get();

	void Run();

	SDL_Window* GetWindow();
private:
	bool isRunning = true;
	float dt = 0.f;
	float fixed_dt = 1.f / 10.f;

	SDL_Window* window;
	SDL_Renderer* renderer;
	SDL_Texture* texture;
	SDL_Event event;

	static GameManager* m_inst;

	float scale_zoom = 50.f;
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
	
	void DrawBrush();

	void HandleMovements(const bool* keystate);

	void RecenterPlane();
};

#endif