#ifndef GUISLIDER_H
#define GUISLIDER_H

#include "Color.h"
#include <SDL3/SDL.h>

inline constexpr float hitbox_margin = 20.f;

enum DataType
{
	INT,
	FLOAT
};

struct GUISlider
{
public:
	SDL_FRect rect;
	SDL_FRect frame;

	SDL_FRect circle;

	bool update_kernel = false;
	bool update_neighbors = false;
	bool update_growth = false;

	static GUISlider* selected;
private:
	DataType type;
	void* data;

	float ratio = 0.f;
	float min = 0.f;
	float max = 0.f;

	float slider_size = 0.f;
	float slider_posX = 0.f, slider_posY = 0.f;

public:
	GUISlider(SDL_FRect _rect, float border_size, float _min, float _max, void* _data, DataType _type);
	
	bool Update(float mouseX, float mouseY);
	void Draw(SDL_Renderer* renderer);

	float GetRatio() const;
	float GetValueFromRatio() const;

	bool IsCollidingMouse(float x, float y);

	//if true, the data has been changed
	bool UpdateData();

private:
	void UpdatePosition();
	void UpdateRatio(float x);

};

#endif