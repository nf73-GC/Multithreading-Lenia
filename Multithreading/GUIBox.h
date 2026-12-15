#ifndef GUIBOX_H
#define GUIBOX_H

#include "Color.h"
#include "vec2f.hpp"

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <iostream>

struct GUIBox
{
	SDL_FRect rect;
	Color color;

	TTF_Text* ttf = nullptr;
	vec2f text_pos;

	GUIBox(SDL_FRect _rect, float _border_size, Color _color, Color _frame_color, std::string text = "");

	void Draw(SDL_Renderer* renderer);
	void SetText(std::string new_text);
	void ChangeFont(TTF_Font* font);
protected:
	SDL_FRect frame;
	Color frame_color;
};

#endif