#include "GamePanel.h"

#include "GUIBox.h"
#include "GUISlider.h"

#include "Kernel.h"

#include "Grid.h"
#include "GameManager.h"

void GamePanel::Init()
{
	const float panel_length = (float)(WINDOW_WIDTH - WINDOW_HEIGHT);
	rects.push_back({ SDL_FRect(WINDOW_HEIGHT, 0.f, panel_length, WINDOW_HEIGHT), Color(30, 30, 30)});

	InitButtons(panel_length);
	InitSliders(panel_length);

	UpdateTextes();
}

void GamePanel::UnInit()
{
	rects.clear();
	textes.clear();

	for (GUISlider* slider : sliders)
	{
		delete slider;
	}

	for (GUIBox* box : boxes)
	{
		delete box;
	}
}

void GamePanel::Update(float mouseX, float mouseY, SDL_Event const& e)
{
	if (e.type != SDL_EVENT_MOUSE_BUTTON_DOWN)
		return;

	for (GUIBox* box : boxes)
	{
		if (box->IsMouseColliding(mouseX, mouseY))
			box->OnClick();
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
			UpdateTextes();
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

	for (const auto& [id, pair] : textes)
	{
		TTF_DrawRendererText(pair.first, pair.second.x, pair.second.y);
	}
}

void GamePanel::UpdateTextes()
{
	{
		std::string txt = "Mu = " + std::to_string(Kernel::mu);
		TTF_SetTextString(textes[TXT_MU].first, txt.c_str(), txt.size());
	}
	{
		std::string txt = "Sigma = " + std::to_string(Kernel::sigma);
		TTF_SetTextString(textes[TXT_SIGMA].first, txt.c_str(), txt.size());
	}
	{
		std::string txt = "Delta = " + std::to_string(GameManager::Get()->grid->fixed_dt);
		TTF_SetTextString(textes[TXT_DELTA].first, txt.c_str(), txt.size());
	}
	{
		std::string txt = "Influence Range = " + std::to_string(Kernel::influence_range);
		TTF_SetTextString(textes[TXT_INFLUENCE_RANGE].first, txt.c_str(), txt.size());
	}
	{
		std::string txt = "Brush Size = No";
		TTF_SetTextString(textes[TXT_BRUSH_SIZE].first, txt.c_str(), txt.size());
	}
	{
		std::string txt = "Brush Intensity = No";
		TTF_SetTextString(textes[TXT_BRUSH_INTENSITY].first, txt.c_str(), txt.size());
	}
}

void GamePanel::InitButtons(float panel_length)
{
	const float first_y = 50.f;
	GUIBox* help = new GUIBox({ WINDOW_HEIGHT + panel_length * 0.20f, first_y, 140, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Help");
	help->callback = []() { SDL_ShowSimpleMessageBox(0, "Help !", "TODO", GameManager::Get()->GetWindow()); };
	boxes.push_back(help);

	//

	const float second_y = 100.f;
	GUIBox* play = new GUIBox({ WINDOW_HEIGHT + panel_length * 0.15f, second_y, 80, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Play");
	play->callback = []() { GameManager::Get()->isPaused = false; };
	boxes.push_back(play);

	GUIBox* gen_perlin = new GUIBox({ WINDOW_HEIGHT + panel_length * 0.15f + 120, second_y, 150, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Generate Perlin");
	gen_perlin->callback = []() { GameManager::Get()->grid->InitAsNoise(true); };
	boxes.push_back(gen_perlin);
	//

	const float third_y = 150.f;
	GUIBox* pause = new GUIBox({ WINDOW_HEIGHT + panel_length * 0.15f, third_y, 80, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Pause");
	pause->callback = []() { GameManager::Get()->isPaused = true; };
	boxes.push_back(pause);

	GUIBox* gen_snow = new GUIBox({ WINDOW_HEIGHT + panel_length * 0.15f + 120, third_y, 150, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Generate Snow");
	gen_snow->callback = []() { GameManager::Get()->grid->InitAsNoise(false); };
	boxes.push_back(gen_snow);
}

void GamePanel::InitSliders(float panel_length)
{
	const float slider_width = 175.f;
	const float slider_height = 12.f;

	GameManager* gm = GameManager::Get();

	const float panel_offset = panel_length * 0.25f;
	const float offset_x = WINDOW_HEIGHT + panel_offset - slider_width * 0.5f;

	//FIRST ROW
	TTF_Text* tmu = TTF_CreateText(gm->text_engine, gm->font, "", 0);
	TTF_SetTextColor(tmu, 255, 255, 255, 255);
	textes[TXT_MU] = { tmu, vec2f(std::roundf(offset_x), 210) };
	sliders.push_back(new GUISlider({ offset_x, 250, slider_width, slider_height }, 5.f, 0.01f, 0.25f, &Kernel::mu, DataType::FLOAT));

	TTF_Text* tsigma = TTF_CreateText(gm->text_engine, gm->font, "", 0);
	TTF_SetTextColor(tsigma, 255, 255, 255, 255);
	textes[TXT_SIGMA] = { tsigma, vec2f(std::roundf(offset_x + slider_width * 1.5f), 210) };
	sliders.push_back(new GUISlider({ offset_x + slider_width * 1.5f, 250, slider_width, slider_height }, 5.f, 0.001f, 0.1f, &Kernel::sigma, DataType::FLOAT));

	//SECOND ROW
	TTF_Text* tdelta = TTF_CreateText(gm->text_engine, gm->font, "", 0);
	TTF_SetTextColor(tdelta, 255, 255, 255, 255);
	textes[TXT_DELTA] = { tdelta, vec2f(std::roundf(offset_x), 285) };
	sliders.push_back(new GUISlider({ offset_x, 325, slider_width, slider_height }, 5.f, 0.f, 1.f, &GameManager::Get()->grid->fixed_dt, DataType::FLOAT));

	TTF_Text* trange = TTF_CreateText(gm->text_engine, gm->font, "", 0);
	TTF_SetTextColor(trange, 255, 255, 255, 255);
	textes[TXT_INFLUENCE_RANGE] = { trange, vec2f(std::roundf(offset_x + slider_width * 1.5f), 285) };
	sliders.push_back(new GUISlider({ offset_x + slider_width * 1.5f, 325, slider_width, slider_height }, 5.f, 1.f, 16.f, &Kernel::influence_range, DataType::INT));

	//THIRD ROW
	TTF_Text* tbrushsize = TTF_CreateText(gm->text_engine, gm->font, "", 0);
	TTF_SetTextColor(tbrushsize, 255, 255, 255, 255);
	textes[TXT_BRUSH_SIZE] = { tbrushsize, vec2f(std::roundf(offset_x), 360) };
	sliders.push_back(new GUISlider({ offset_x, 400, slider_width, slider_height }, 5.f, 1.f, 100.f, nullptr, DataType::FLOAT));

	TTF_Text* tbrushintensity = TTF_CreateText(gm->text_engine, gm->font, "", 0);
	TTF_SetTextColor(tbrushintensity, 255, 255, 255, 255);
	textes[TXT_BRUSH_INTENSITY] = { tbrushintensity, vec2f(std::roundf(offset_x + slider_width * 1.5f), 360) };
	sliders.push_back(new GUISlider({ offset_x + slider_width * 1.5f, 400, slider_width, slider_height }, 5.f, 0.f, 1.f, nullptr, DataType::FLOAT));

}
