#ifndef GAMEPANEL_H
#define GAMEPANEL_H

#include <vector>
#include <SDL3/SDL_render.h>

#include "Color.h"

struct GUISlider;
struct GUIBox;

class GamePanel
{
public:
	GamePanel() = default;

	void Init();
	void UnInit();

	void Update(float mouseX, float mouseY);
	void Draw(SDL_Renderer* renderer);

private:
	std::vector<std::pair<SDL_FRect, Color>> rects;
	std::vector<GUISlider*> sliders;
	std::vector<GUIBox*> boxes;
};

#endif