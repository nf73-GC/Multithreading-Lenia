#include "GamePanel.h"

#include "GUIButton.h"
#include "GUISlider.h"

#include "Kernel.h"

#include "Grid.h"
#include "GameManager.h"

void GamePanel::Init()
{
	script_shell = Kernel::bodyShellLua;
	script_growth = Kernel::bodyGrowthLua;

	const float panel_length = (float)(WINDOW_WIDTH - WINDOW_HEIGHT);

	InitTop(panel_length);
	InitMiddle(panel_length);
	InitBottom(panel_length);

	UpdateTextes();
}

void GamePanel::UnInit()
{
	boxes.clear();
	rects.clear();
	textes.clear();

	for (GUISlider* slider : sliders)
	{
		delete slider;
	}

	for (GUIButton* button : buttons)
	{
		delete button;
	}
}

void GamePanel::Update(float mouseX, float mouseY, SDL_Event const& e)
{
	if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
	{
		for (GUIButton* button : buttons)
		{
			if (button->IsMouseColliding(mouseX, mouseY))
				button->OnClick();
		}
	}

	if (edit_scripted_type != SCRIPT_NONE)
	{
		GUIBox* box_to_update = nullptr;

		switch (edit_scripted_type)
		{
		case SCRIPT_SHELL:
			box_to_update = gui_shell;
			break;
		case SCRIPT_GROWTH:
			box_to_update = gui_growth;
			break;

		default:
			break;
		}

		if (e.type == SDL_EVENT_TEXT_INPUT)
		{
			input_string->insert(cursor_index, e.text.text);
			cursor_index++;

			box_to_update->SetText(*input_string);
		}
		else if (e.type == SDL_EVENT_KEY_DOWN)
		{
			if (e.key.key == SDLK_LEFT && cursor_index > 0)
				cursor_index--;
			else if (e.key.key == SDLK_RIGHT && cursor_index < input_string->size())
				cursor_index++;

			if (e.key.key == SDLK_BACKSPACE && !input_string->empty())
			{
				cursor_index--;
				input_string->erase(cursor_index, 1);

				box_to_update->SetText(*input_string);
			}

			else if (e.key.key == SDLK_ESCAPE)
				edit_scripted_type = SCRIPT_NONE;

			else if (e.key.key == SDLK_RETURN)
			{
				input_string->insert(cursor_index, "\n");
				cursor_index++;

				box_to_update->SetText(*input_string);
			}

			else if (e.key.key == SDLK_V && (e.key.mod & SDL_KMOD_CTRL))
			{
				char* clipboard = SDL_GetClipboardText();

				if (clipboard) {
					input_string->insert(cursor_index, clipboard);
					cursor_index += strlen(clipboard);

					box_to_update->SetText(*input_string);

					SDL_free(clipboard);
				}
			}
		}
	}
}

void GamePanel::Update(float mouseX, float mouseY)
{
	if (GameManager::Get()->mouse_pressed_once)
	{
		for (GUISlider* slider : sliders)
		{
			if (slider->IsCollidingMouse(mouseX, mouseY))
			{
				GUISlider::selected = slider;
			}
		}
	}

	GUISlider* selected = GUISlider::selected;

	if (selected != nullptr)
	{
		bool update = selected->Update(mouseX, mouseY);

		if (update)
		{
			GameManager::Get()->grid->UpdateKernel(selected->update_kernel, selected->update_neighbors, selected->update_growth);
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

	for (GUIButton* button : buttons)
	{
		button->Draw(renderer);
	}

	for (const auto& [id, box] : boxes)
	{
		box->Draw(renderer);
	}

	for (const auto& [id, pair] : textes)
	{
		TTF_DrawRendererText(pair.first, pair.second.x, pair.second.y);
	}

	if (input_string == nullptr)
		return;

	DrawCursor(renderer);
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
		std::string txt = "Brush Size = " + std::to_string(GameManager::Get()->grid->brushSize);
		TTF_SetTextString(textes[TXT_BRUSH_SIZE].first, txt.c_str(), txt.size());
	}
	{
		std::string txt = "Brush Intensity = " + std::to_string(GameManager::Get()->grid->brushIntensity);
		TTF_SetTextString(textes[TXT_BRUSH_INTENSITY].first, txt.c_str(), txt.size());
	}
	{
		std::string txt;
		GameManager::Get()->grid->isPainting ? txt = "Current : Paint" : txt = "Current : Erase";
		boxes[BOX_PAINT_MODE]->SetText(txt);
	}
	
}

void GamePanel::InitTop(float panel_length)
{
	rects.push_back({ SDL_FRect(WINDOW_HEIGHT, 0.f, panel_length, WINDOW_HEIGHT), Color(20, 20, 30) });

	GUIBox* title = new GUIBox({ WINDOW_HEIGHT, 0.f, panel_length, 40.f }, 5.f, Color(25, 25, 30), Color(40, 40, 60), "Lenia's Config Panel");
	boxes[BOX_CONFIG_PANEL] = title;

	const float first_y = 50.f;
	GUIButton* help = new GUIButton({ WINDOW_HEIGHT + panel_length * 0.15f, first_y, 80.f, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Help");
	
	help->callback = []()
		{
			std::string tutorial =
				"Welcome to Lenia Simulation Tutorial !\n\n"

				"----------------------\n\n"

				"Keyboard & Mouse Controls :\n"
				"ZQSD <-> WASD / Arrows = Move\n"
				"Mouse Wheel = Zoom\n"
				"Mouse Click = Paint or Erase (see current mode)\n"
				"R = Recenter the view\n"
				"\n"
				"----------------------\n"
				"\n"
				"How Lenia works :\n"
				"Each cell has a value between 0 (empty) and 1 (full).\n"
				"At every step, a cell :\n"
				"  1. measures U, the weighted average of its neighbors\n"
				"  2. computes the growth G(U)\n"
				"  3. updates : new value = old value + Delta * G(U) (kept in 0..1)\n"
				"\n"
				"----------------------\n"
				"\n"
				"Parameters :\n"
				"Mu = the ideal neighborhood density. With the default growth,\n"
				"     cells grow the most when U = Mu.\n"
				"Sigma = tolerance around Mu. Small = strict, large = permissive.\n"
				"Delta = time step. Small = smooth and slow, large = fast and abrupt.\n"
				"Influence Range = radius (in cells) of the neighborhood.\n"
				"     Larger = bigger structures, but slower to compute.\n"
				"\n"
				"Growth function G(U) = how a cell reacts to its neighborhood.\n"
				"     Positive = grows, negative = decays. Default : bell curve\n"
				"     from -1 to +1, centered on Mu, of width Sigma.\n"
				"Shell function K(r) = weight of a neighbor depending on its\n"
				"     distance r (0 = center, 1 = edge of the range).\n"
				"     Default : a smooth ring, strongest at r = 0.5.\n"
				"Both can be edited (Lua), then validated with \"Apply\".\n"
				"\n"
				"Brush Size / Intensity = size and strength of painting or erasing.\n";

			SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Help !", tutorial.c_str(), GameManager::Get()->GetWindow());
		};
	buttons.push_back(help);

	GUIButton* clear = new GUIButton({ WINDOW_HEIGHT + panel_length * 0.15f + 120.f, first_y, 80.f, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Clear");
	clear->callback = []() { GameManager::Get()->grid->Clear();};
	buttons.push_back(clear);

	GUIBox* paintmode = new GUIBox({ WINDOW_HEIGHT + panel_length * 0.15f + 240.f, first_y, 150.f, 40 }, 10.f, Color(135, 139, 153), Color(146, 151, 171), "Current : Paint");
	boxes[BOX_PAINT_MODE] = paintmode;
	//

	const float second_y = 100.f;
	GUIButton* play = new GUIButton({ WINDOW_HEIGHT + panel_length * 0.15f, second_y, 80, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Play");
	play->callback = []() { GameManager::Get()->grid->isPaused = false; };
	buttons.push_back(play);

	GUIButton* gen_perlin = new GUIButton({ WINDOW_HEIGHT + panel_length * 0.15f + 120, second_y, 150, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Generate Perlin");
	gen_perlin->callback = []() { GameManager::Get()->grid->InitAsNoise(true); };
	buttons.push_back(gen_perlin);

	//TODO DEFINE
	GUIButton* paint = new GUIButton({ WINDOW_HEIGHT + panel_length * 0.15f + 120 + 190, second_y, 80, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Paint");
	paint->callback = [&]() { GameManager::Get()->grid->isPainting = true; UpdateTextes(); };
	buttons.push_back(paint);
	//

	const float third_y = 150.f;
	GUIButton* pause = new GUIButton({ WINDOW_HEIGHT + panel_length * 0.15f, third_y, 80, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Pause");
	pause->callback = []() { GameManager::Get()->grid->isPaused = true; };
	buttons.push_back(pause);

	GUIButton* gen_snow = new GUIButton({ WINDOW_HEIGHT + panel_length * 0.15f + 120, third_y, 150, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Generate Snow");
	gen_snow->callback = []() { GameManager::Get()->grid->InitAsNoise(false); };
	buttons.push_back(gen_snow);

	GUIButton* erase = new GUIButton({ WINDOW_HEIGHT + panel_length * 0.15f + 120 + 190, third_y, 80, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Erase");
	erase->callback = [&]() { GameManager::Get()->grid->isPainting = false; UpdateTextes();  };
	buttons.push_back(erase);
}

void GamePanel::InitBottom(float panel_length)
{
	const float box_length = 400.f;
	const float apply_length = 70.f;

	const float line_length = box_length + apply_length + 10.f;
	const float offset_x = (WINDOW_WIDTH - WINDOW_HEIGHT - line_length) * 0.5f;

	const float first_y = 380.f;
	GUIButton* applyshell = new GUIButton({ WINDOW_HEIGHT + offset_x + box_length + 10.f, first_y, apply_length, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Apply");
	applyshell->callback = [this]()
		{ 
			StopWriting();

			if (Kernel::TryOverrideShell(script_shell))
				GameManager::Get()->grid->UpdateKernel(true, true, false);
			else
				SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Function Error !", "The function couldn't be overriden, please check the syntax or the return type", GameManager::Get()->GetWindow());
		};
	buttons.push_back(applyshell);

	GUIBox* boxShell = new GUIBox({ WINDOW_HEIGHT + offset_x, first_y, box_length, 40 }, 10.f, Color(135, 139, 153), Color(146, 151, 171), "function ShellFunction(r)");
	boxes[BOX_SHELL] = boxShell;

	GUIButton* test_input_shell = new GUIButton({ WINDOW_HEIGHT + offset_x, first_y + 50.f, line_length, 110.f }, 10.f, Color(35, 39, 53), Color(46, 51, 71), script_shell.c_str());
	test_input_shell->ChangeFont(GameManager::Get()->minifont);
	test_input_shell->callback = [&]()
		{
			StartWriting(SCRIPT_SHELL);
		};
	gui_shell = test_input_shell;
	buttons.push_back(test_input_shell);
	//

	const float second_y = 550.f;
	GUIButton* applygrowth = new GUIButton({ WINDOW_HEIGHT + offset_x + box_length + 10.f, second_y, apply_length, 40 }, 10.f, Color(35, 39, 53), Color(46, 51, 71), "Apply");
	applygrowth->callback = [this]()
		{ 
			StopWriting();

			if (Kernel::TryOverrideGrowth(script_growth))
				GameManager::Get()->grid->UpdateKernel(false, false, true);
			else
				SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Function Error !", "The function couldn't be overriden, please check the syntax or the return type", GameManager::Get()->GetWindow());
		};
	buttons.push_back(applygrowth);

	GUIBox* boxgrowth = new GUIBox({ WINDOW_HEIGHT + offset_x, second_y, box_length, 40 }, 10.f, Color(135, 139, 153), Color(146, 151, 171), "function GrowthFunction(u, mu, sigma)");
	boxes[BOX_GROWTH] = boxgrowth;

	GUIButton* test_input_growth = new GUIButton({ WINDOW_HEIGHT + offset_x, second_y + 50.f, line_length, 110.f }, 10.f, Color(35, 39, 53), Color(46, 51, 71), script_growth.c_str());
	test_input_growth->ChangeFont(GameManager::Get()->minifont);
	test_input_growth->callback = [&]()
		{
			StartWriting(SCRIPT_GROWTH);
		};
	gui_growth = test_input_growth;
	buttons.push_back(test_input_growth);
}

void GamePanel::InitMiddle(float panel_length)
{
	const float slider_width = 175.f;
	const float slider_height = 12.f;

	GameManager* gm = GameManager::Get();

	const float panel_offset = panel_length * 0.25f;
	const float offset_x = WINDOW_HEIGHT + panel_offset - slider_width * 0.5f;

	//FIRST ROW
	const float first_y = 235.f;
	TTF_Text* tmu = TTF_CreateText(gm->text_engine, gm->font, "", 0);
	TTF_SetTextColor(tmu, 255, 255, 255, 255);
	textes[TXT_MU] = { tmu, vec2f(std::roundf(offset_x), first_y - 30.f) };
	GUISlider* slider_mu = new GUISlider({ offset_x, first_y, slider_width, slider_height }, 5.f, 0.01f, 0.25f, &Kernel::mu, DataType::FLOAT);
	slider_mu->update_growth = true;
	sliders.push_back(slider_mu);

	TTF_Text* tsigma = TTF_CreateText(gm->text_engine, gm->font, "", 0);
	TTF_SetTextColor(tsigma, 255, 255, 255, 255);
	textes[TXT_SIGMA] = { tsigma, vec2f(std::roundf(offset_x + slider_width * 1.5f), first_y - 30.f) };
	GUISlider* slider_sigma = new GUISlider({ offset_x + slider_width * 1.5f, first_y, slider_width, slider_height }, 5.f, 0.001f, 0.1f, &Kernel::sigma, DataType::FLOAT);
	slider_sigma->update_growth = true;
	sliders.push_back(slider_sigma);

	//SECOND ROW
	const float second_y = 295.f;
	TTF_Text* tdelta = TTF_CreateText(gm->text_engine, gm->font, "", 0);
	TTF_SetTextColor(tdelta, 255, 255, 255, 255);
	textes[TXT_DELTA] = { tdelta, vec2f(std::roundf(offset_x), second_y - 30.f) };
	GUISlider* slider_delta = new GUISlider({ offset_x, second_y, slider_width, slider_height }, 5.f, 0.f, 0.5f, &GameManager::Get()->grid->fixed_dt, DataType::FLOAT);
	sliders.push_back(slider_delta);

	TTF_Text* trange = TTF_CreateText(gm->text_engine, gm->font, "", 0);
	TTF_SetTextColor(trange, 255, 255, 255, 255);
	textes[TXT_INFLUENCE_RANGE] = { trange, vec2f(std::roundf(offset_x + slider_width * 1.5f), second_y - 30.f) };
	GUISlider* slider_range = new GUISlider({ offset_x + slider_width * 1.5f, second_y, slider_width, slider_height }, 5.f, 1.f, 24.f, &Kernel::influence_range, DataType::INT);
	slider_range->update_kernel = true;
	slider_range->update_neighbors = true;
	sliders.push_back(slider_range);

	//THIRD ROW
	const float third_y = 345.f;
	TTF_Text* tbrushsize = TTF_CreateText(gm->text_engine, gm->font, "", 0);
	TTF_SetTextColor(tbrushsize, 255, 255, 255, 255);
	textes[TXT_BRUSH_SIZE] = { tbrushsize, vec2f(std::roundf(offset_x), third_y - 30.f) };
	GUISlider* slider_brushSize = new GUISlider({ offset_x, third_y, slider_width, slider_height }, 5.f, 1.f, 100.f, &GameManager::Get()->grid->brushSize, DataType::FLOAT);
	sliders.push_back(slider_brushSize);

	TTF_Text* tbrushintensity = TTF_CreateText(gm->text_engine, gm->font, "", 0);
	TTF_SetTextColor(tbrushintensity, 255, 255, 255, 255);
	textes[TXT_BRUSH_INTENSITY] = { tbrushintensity, vec2f(std::roundf(offset_x + slider_width * 1.5f), third_y - 30.f) };
	GUISlider* slider_brushIntensity = new GUISlider({ offset_x + slider_width * 1.5f, third_y, slider_width, slider_height }, 5.f, 0.f, 1.f, &GameManager::Get()->grid->brushIntensity, DataType::FLOAT);
	sliders.push_back(slider_brushIntensity);
}

void GamePanel::StartWriting(CurrentEditedScript script)
{
	edit_scripted_type = script;

	switch (script)
	{
	case SCRIPT_SHELL:
		cursor_index = script_shell.size();
		input_gui = gui_shell;
		input_string = &script_shell;
		break;
	case SCRIPT_GROWTH:
		cursor_index = script_growth.size();
		input_gui = gui_growth;
		input_string = &script_growth;
		break;

	default:
		StopWriting();
		return;
	}

	SDL_StartTextInput(GameManager::Get()->GetWindow());
}

void GamePanel::DrawCursor(SDL_Renderer* renderer)
{
	TTF_Font* font = GameManager::Get()->minifont;

	std::string before = input_string->substr(0, cursor_index);

	int line_count = 0;
	for (char c : before)
	{
		if (c == '\n')
			line_count++;
	}

	size_t last_new_line = before.rfind('\n');
	std::string current_line = (last_new_line == std::string::npos) ? before : before.substr(last_new_line + 1);

	int line_w = 0;
	int text_h = TTF_GetFontHeight(font);

	if (!current_line.empty())
		TTF_GetStringSize(font, current_line.c_str(), current_line.size(), &line_w, nullptr);

	int line_skip = TTF_GetFontLineSkip(font);
	bool show_cursor = (SDL_GetTicks() / 500) % 2 == 0;

	if (show_cursor) {
		SDL_FRect cursorRect =
		{
			input_gui->text_pos.x + (float)(line_w),
			input_gui->text_pos.y + (float)(line_count * line_skip),
			2.0f,
			static_cast<float>(text_h)
		};

		SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // Blanc
		SDL_RenderFillRect(renderer, &cursorRect);
	}
}

void GamePanel::StopWriting()
{
	cursor_index = 0;
	edit_scripted_type = SCRIPT_NONE;
	input_gui = nullptr;
	input_string = nullptr;

	SDL_StopTextInput(GameManager::Get()->GetWindow());
}
