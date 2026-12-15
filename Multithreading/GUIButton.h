#ifndef GUIBUTTON_H
#define GUIBUTTON_H

#include "GUIBox.h"
#include <functional>

struct GUIButton : public GUIBox
{
	std::function<void(void)> callback = nullptr;

	GUIButton(SDL_FRect _rect, float _border_size, Color _color, Color _frame_color, std::string text = "");

	bool IsMouseColliding(float x, float y) const;
	void OnClick();

private:
	SDL_FRect frame;
	Color frame_color;
};

#endif