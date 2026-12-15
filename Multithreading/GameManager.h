#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <vector>

#include "Kernel.h"
#include <stdint.h>
#include <string>

#include "GUIBox.h"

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

	TTF_TextEngine* text_engine = nullptr;
	TTF_Font* font = nullptr;

	SDL_Texture* circle_tex = nullptr;

	GUISlider* slidertest = nullptr;

	GamePanel* game_panel = nullptr;

public:
	GameManager();
	~GameManager();

	static GameManager* Get();

	void Run();
	void DisplayData();

private:
	bool isPaused = false;

	bool isRunning = true;
	float dt = 0.f;
	float fixed_dt = 1.f / 10.f;

	SDL_Window* window;
	SDL_Renderer* renderer;
	SDL_Texture* texture;
	SDL_Event event;

	static GameManager* m_inst;

	float scale_zoom = 1000.f;
	float move_speed = 200.f;

	int zoom_factor = 1;
	int moveX = 0, moveY = 0;

	std::string window_name = "";
	float delay_name = 1.f;

	std::vector<GUIBox> gui_boxes;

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

	void DrawAt(float mouseX, float mouseY);

	void HandleMovements(const bool* keystate);
};

#endif