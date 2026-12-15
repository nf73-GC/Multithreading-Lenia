#include "GUISlider.h"
#include "GameManager.h"

#include <algorithm>

GUISlider::GUISlider(SDL_FRect _rect, float border_size, float _min, float _max, void* _data, DataType _type) : frame(_rect), min(_min), max(_max), data(_data), type(_type)
{
	if (data == nullptr)
		ratio = 0.5f;

	else if(type == INT)
	{
		ratio = ((float)*reinterpret_cast<int*>(data) - _min) / (_max - _min);
	}
	else if (type == FLOAT)
	{
		ratio = (*reinterpret_cast<float*>(data) - _min) / (_max - _min);
	}

	rect = { frame.x + border_size * 0.5f , frame.y + border_size * 0.5f, frame.w - border_size, frame.h - border_size };

	float circle_scale = 2.f;

	slider_size = frame.h * circle_scale;
	slider_posY = frame.y + frame.h * 0.5f - slider_size * 0.5f;

	circle = { 0.f, slider_posY, slider_size, slider_size };
	UpdatePosition();
}

bool GUISlider::Update(float mouseX, float mouseY)
{
	if (!IsCollidingMouse(mouseX, mouseY) || GameManager::Get()->mouse_pressed == false)
	{
		if (update == true)
		{
			update = false;
			return UpdateData();
		}

		return false;
	}

	update = true;

	UpdateRatio(mouseX);
	UpdatePosition();

	return false;
}

void GUISlider::Draw(SDL_Renderer* renderer)
{
	SDL_SetRenderDrawColor(renderer, 175, 175, 73, 255);
	SDL_RenderFillRect(renderer, &frame);

	SDL_SetRenderDrawColor(renderer, 255, 255, 173, 255);
	SDL_RenderFillRect(renderer, &rect);

	SDL_RenderTexture(renderer, GameManager::Get()->circle_tex, NULL, &circle);
}

void GUISlider::UpdatePosition()
{
	const float min_x = frame.x - slider_size * 0.5f;
	const float max_x = min_x + frame.w;

	slider_posX = min_x + ratio * (max_x - min_x);

	circle.x = slider_posX;
}

bool GUISlider::IsCollidingMouse(float x, float y)
{
	if (x < frame.x - hitbox_margin || x > frame.x + frame.w + hitbox_margin)
		return false;

	if (y < frame.y - hitbox_margin || y > frame.y + frame.h + hitbox_margin)
		return false;

	return true;
}

void GUISlider::UpdateRatio(float x)
{
	ratio = std::clamp((x - frame.x) / (frame.w), 0.f, 1.f);
}

bool GUISlider::UpdateData()
{
	if (data == nullptr)
		return false;

	bool value_changed = false;

	if (type == INT)
	{
		int result = GetValueFromRatio();
		int* dat = reinterpret_cast<int*>(data);

		if (result != *dat)
		{
			value_changed = true;
			*dat = result;
		}
	}
	else if (type == FLOAT)
	{
		float result = GetValueFromRatio();
		float* dat = reinterpret_cast<float*>(data);

		std::cout << (result - *dat) << std::endl;

		if ((fabsf(result - *dat)) >= 1e-6f)
		{
			value_changed = true;
			*dat = result;
		}
	}

	return value_changed;
}

float GUISlider::GetRatio() const
{
	return ratio;
}

float GUISlider::GetValueFromRatio() const
{
	return min + ratio * (max - min);
}
