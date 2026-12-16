#include "GUIBox.h"
#include "GUIBox.h"
#include "GUIBox.h"
#include "GameManager.h"

GUIBox::GUIBox(SDL_FRect _rect, float border_size, Color _color, Color _frame_color, std::string text) : frame(_rect), color(_color), frame_color(_frame_color)
{
	rect = { frame.x + border_size * 0.5f , frame.y + border_size * 0.5f, frame.w - border_size, frame.h - border_size };

	ttf = TTF_CreateText(GameManager::Get()->text_engine, GameManager::Get()->font, text.c_str(), text.size());
	TTF_SetTextColor(ttf, 255, 255, 255, 255);

	int w = 0, h = 0;
	TTF_GetTextSize(ttf, &w, &h);

	text_pos = { std::roundf(rect.x + rect.w * 0.5f - w * 0.5f), std::roundf(rect.y + rect.h * 0.5f - h * 0.5f) };
}

void GUIBox::Draw(SDL_Renderer* renderer)
{
	SDL_SetRenderDrawColor(renderer, frame_color.r, frame_color.g, frame_color.b, frame_color.a);
	SDL_RenderFillRect(renderer, &frame);

	SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
	SDL_RenderFillRect(renderer, &rect);

	TTF_DrawRendererText(ttf, text_pos.x, text_pos.y);
}

void GUIBox::SetText(std::string new_text)
{
	TTF_SetTextString(ttf, new_text.c_str(), new_text.size());

	int w = 0, h = 0;
	TTF_GetTextSize(ttf, &w, &h);
	text_pos = { std::roundf(rect.x + rect.w * 0.5f - w * 0.5f), std::roundf(rect.y + rect.h * 0.5f - h * 0.5f) };
}

void GUIBox::ChangeFont(TTF_Font* font)
{
	TTF_SetTextFont(ttf, font);

	int w = 0, h = 0;
	TTF_GetTextSize(ttf, &w, &h);
	text_pos = { std::roundf(rect.x + rect.w * 0.5f - w * 0.5f), std::roundf(rect.y + rect.h * 0.5f - h * 0.5f) };
}
