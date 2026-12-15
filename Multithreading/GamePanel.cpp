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

	const float slider_width = 175.f;
	const float slider_height = 12.f;

	GameManager* gm = GameManager::Get();

	const float panel_offset = panel_length * 0.25f;
	const float offset_x = WINDOW_HEIGHT + panel_offset - slider_width * 0.5f;

	TTF_Text* tdelta = TTF_CreateText(gm->text_engine, gm->font, "delta", 5);
	TTF_SetTextColor(tdelta, 255, 255, 255, 255);

	textes[TXT_DELTA] = { tdelta, vec2f(offset_x, 110)};
	sliders.push_back(new GUISlider({offset_x, 150, slider_width, slider_height }, 5.f, 0.f, 1.f, &GameManager::Get()->grid->fixed_dt, DataType::FLOAT));

	//////

	TTF_Text* tmu = TTF_CreateText(gm->text_engine, gm->font, "mu", 2);
	TTF_SetTextColor(tmu, 255, 255, 255, 255);

	textes[TXT_MU] = { tmu, vec2f(offset_x, 185)};
	sliders.push_back(new GUISlider({ offset_x, 225, slider_width, slider_height }, 5.f, 0.01f, 0.25f, &Kernel::mu, DataType::FLOAT));

	/////

	TTF_Text* tsigma = TTF_CreateText(gm->text_engine, gm->font, "sigma", 5);
	TTF_SetTextColor(tsigma, 255, 255, 255, 255);

	textes[TXT_SIGMA] = { tsigma, vec2f(offset_x, 260)};
	sliders.push_back(new GUISlider({ offset_x, 300, slider_width, slider_height }, 5.f, 0.001f, 0.1f, & Kernel::sigma, DataType::FLOAT));

	//sliders.push_back(new GUISlider({ offsetX + WINDOW_HEIGHT + panel_length * 0.5f - slider_width * 0.5f, 375, slider_width, slider_height }, 5.f, 1.f, 16.f, &Kernel::influence_range, DataType::INT));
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
	//std::cout << "\033[2J\033[H";

	//std::string txt =
	//	"< Welcome to Lenia Simulation ! >\n"
	//	"General Controls | [ESCAPE] = Quit | [ENTER] = toggle Pause/Resume\n"
	//	"Noise Generation | [F5] = Perlin | [F6] = Snow\n"
	//	"Influence range (More -> less perfs) = " + std::to_string(Kernel::influence_range) + " | [O] = add | [P] = remove\n"
	//	"Fixed Deltatime = " + std::to_string(grid->fixed_dt) + " | [T] = add | [Y] = remove | [U] = reset \n"
	//	"mu = " + std::to_string(Kernel::mu) + " | [G] = add | [H] = remove\n"
	//	"sigma = " + std::to_string(Kernel::sigma) + " | [B] = add | [N] = remove\n";

	{
		std::string txt = "mu = " + std::to_string(Kernel::mu);
		TTF_SetTextString(textes[TXT_MU].first, txt.c_str(), txt.size());
	}
	{
		std::string txt = "sigma = " + std::to_string(Kernel::sigma);
		TTF_SetTextString(textes[TXT_SIGMA].first, txt.c_str(), txt.size());
	}
	{
		std::string txt = "delta = " + std::to_string(GameManager::Get()->grid->fixed_dt);
		TTF_SetTextString(textes[TXT_DELTA].first, txt.c_str(), txt.size());
	}
}
