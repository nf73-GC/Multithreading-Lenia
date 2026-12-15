#include "GUIBox.h"

GUIBox::GUIBox(SDL_FRect _rect, Color _color, bool _fill) : rect(_rect), color(_color), fill(_fill)
{
}

bool GUIBox::IsMouseColliding(float x, float y) const
{
	if (x < rect.x || x > rect.x + rect.w)
		return false;

	if (y < rect.y || y > rect.y + rect.h)
		return false;

	return true;
}

void GUIBox::Draw(SDL_Renderer* renderer)
{
	SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

	if (fill)
		SDL_RenderFillRect(renderer, &rect);
	else
		SDL_RenderRect(renderer, &rect);
}
