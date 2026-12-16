#include "GUIButton.h"
#include "GameManager.h"

GUIButton::GUIButton(SDL_FRect _rect, float _border_size, Color _color, Color _frame_color, std::string text)
	: GUIBox(_rect, _border_size, _color, _frame_color, text)
{
}

bool GUIButton::IsMouseColliding(float x, float y) const
{
	if (x < rect.x || x > rect.x + rect.w)
		return false;

	if (y < rect.y || y > rect.y + rect.h)
		return false;

	return true;
}

void GUIButton::OnClick()
{
	if (callback)
		callback();
};
