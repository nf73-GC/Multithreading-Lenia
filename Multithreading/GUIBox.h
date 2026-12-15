#ifndef GUIBOX_H
#define GUIBOX_H

#include "Color.h"

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

#include <iostream>

struct GUIBox
{
	SDL_FRect rect;
	Color color;

	bool fill;

	GUIBox(SDL_FRect _rect, Color _color, bool fill);

	bool IsMouseColliding(float x, float y) const;
	void Draw(SDL_Renderer* renderer);
	virtual void OnClick() { std::cout << "Clicked !\n"; };
};

#endif