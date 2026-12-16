#ifndef GAMEPANEL_H
#define GAMEPANEL_H

#include "vec2f.hpp"

#include <vector>
#include <SDL3/SDL_render.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "Color.h"
#include <string>

#include <unordered_map>

struct GUISlider;
struct GUIBox;
struct GUIButton;

enum BoxesID
{
	BOX_CONFIG_PANEL,
	BOX_PAINT_MODE,
	BOX_SHELL,
	BOX_GROWTH
};

enum CurrentEditedScript
{
	SCRIPT_NONE,
	SCRIPT_SHELL,
	SCRIPT_GROWTH
};

class GamePanel
{
public:
	CurrentEditedScript edit_scripted_type = SCRIPT_NONE;

public:
	GamePanel() = default;

	void Init();
	void UnInit();

	void Update(float mouseX, float mouseY, SDL_Event const& e);
	void Update(float mouseX, float mouseY);
	void Draw(SDL_Renderer* renderer);

	void StopWriting();

private:
	std::vector<std::pair<SDL_FRect, Color>> rects;
	std::vector<GUISlider*> sliders;
	std::vector<GUIButton*> buttons;
	std::unordered_map<BoxesID, GUIBox*> boxes;

	GUIButton* gui_shell = nullptr;
	std::string script_shell = "";

	GUIButton* gui_growth = nullptr;
	std::string script_growth = "";

	GUIButton* input_gui = nullptr;
	std::string* input_string = nullptr;
	size_t cursor_index = 0;

	void InitTop(float panel_length);
	void InitBottom(float panel_length);
	void InitMiddle(float panel_length);

	void StartWriting(CurrentEditedScript script);

	void DrawCursor(SDL_Renderer* renderer);
};

#endif