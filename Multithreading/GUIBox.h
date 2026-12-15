#ifndef GUIBOX_H
#define GUIBOX_H

#include "Color.h"
#include "vec2f.hpp"

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <iostream>
#include <functional>

struct GUIBox
{
	SDL_FRect rect;
	Color color;
	
	TTF_Text* ttf = nullptr;

	std::function<void(void)> callback = nullptr;

	vec2f text_pos;

	GUIBox(SDL_FRect _rect, float _border_size, Color _color, Color _frame_color, std::string text = "");

	bool IsMouseColliding(float x, float y) const;
	void Draw(SDL_Renderer* renderer);
	void OnClick();

private:
	SDL_FRect frame;
	Color frame_color;
};

#endif