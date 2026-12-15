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

enum TextesID
{
	TXT_MU,
	TXT_SIGMA,

	TXT_DELTA,
	TXT_INFLUENCE_RANGE,

	TXT_BRUSH_SIZE,
	TXT_BRUSH_INTENSITY
};

class GamePanel
{
public:
	GamePanel() = default;

	void Init();
	void UnInit();

	void Update(float mouseX, float mouseY, SDL_Event const& e);
	void Update(float mouseX, float mouseY);
	void Draw(SDL_Renderer* renderer);

	void UpdateTextes();

private:
	std::unordered_map<TextesID, std::pair<TTF_Text*, vec2f>> textes;
	std::vector<std::pair<SDL_FRect, Color>> rects;
	std::vector<GUISlider*> sliders;
	std::vector<GUIBox*> boxes;

	void InitButtons(float panel_length);
	void InitSliders(float panel_length);
};

#endif