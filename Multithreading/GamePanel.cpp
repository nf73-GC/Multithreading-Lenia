#include "GamePanel.h"

#include "defines.h"

#include "GUIBox.h"
#include "GUISlider.h"

#include "Kernel.h"

#include "Grid.h"
#include "GameManager.h"

void GamePanel::Init()
{
	const float panel_length = (float)(WINDOW_WIDTH - WINDOW_HEIGHT);
	rects.push_back({ SDL_FRect(WINDOW_HEIGHT, 0.f, panel_length, WINDOW_HEIGHT), Color(181, 255, 202)});

	const float offsetX = -0.f;
	const float slider_width = 250.f;
	const float slider_height = 15.f;

	sliders.push_back(new GUISlider({ offsetX + WINDOW_HEIGHT + panel_length * 0.5f - slider_width * 0.5f, 150, slider_width, slider_height }, 5.f, 0.f, 1.f, &GameManager::Get()->grid->fixed_dt, DataType::FLOAT));

	sliders.push_back(new GUISlider({ offsetX + WINDOW_HEIGHT + panel_length * 0.5f - slider_width * 0.5f, 225, slider_width, slider_height }, 5.f, 0.01f, 0.25f, &Kernel::mu, DataType::FLOAT));
	sliders.push_back(new GUISlider({ offsetX + WINDOW_HEIGHT + panel_length * 0.5f - slider_width * 0.5f, 300, slider_width, slider_height }, 5.f, 0.001f, 0.1f, & Kernel::sigma, DataType::FLOAT));
	sliders.push_back(new GUISlider({ offsetX + WINDOW_HEIGHT + panel_length * 0.5f - slider_width * 0.5f, 375, slider_width, slider_height }, 5.f, 1.f, 16.f, &Kernel::influence_range, DataType::INT));
}

void GamePanel::UnInit()
{
	rects.clear();

	for (GUISlider* slider : sliders)
	{
		delete slider;
	}

	for (GUIBox* box : boxes)
	{
		delete box;
	}
}

void GamePanel::Update(float mouseX, float mouseY)
{
	for (GUISlider* slider : sliders)
	{
		bool update = slider->Update(mouseX, mouseY);

		if (update)
		{
			GameManager::Get()->grid->UpdateKernel(true, true);
			GameManager::Get()->DisplayData();
		}
	}
}

void GamePanel::Draw(SDL_Renderer* renderer)
{
	for (const auto& [rect, color] : rects)
	{
		SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
		SDL_RenderFillRect(renderer, &rect);
	}

	for (GUISlider* slider : sliders)
	{
		slider->Draw(renderer);
	}

	for (GUIBox* box : boxes)
	{
		box->Draw(renderer);
	}
}