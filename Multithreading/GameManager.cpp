#include "GameManager.h"

#include <SDL3/SDL_keyboard.h>

#include <string>
#include <algorithm>

#include "Grid.h"

#include "GamePanel.h"
#include "GUISlider.h"

GameManager* GameManager::m_inst = nullptr;

GameManager::GameManager()
{
	game_panel = new GamePanel();

	grid = new Grid();
	grid->fixed_dt = fixed_dt;
	grid->Init();

	if (!TTF_Init())
		std::cerr << "Error with TTF\n";

	font = TTF_OpenFont("../../../../res/fonts/Espial-Regular15.ttf", 18.f);
	minifont = TTF_CopyFont(font);
	TTF_SetFontSize(minifont, 13.f);

	if (!font)
		std::cerr << "Error with font\n";
	
	RecenterPlane();
}

GameManager::~GameManager()
{
	Kernel::CloseLuaState();
}

GameManager* GameManager::Get()
{
	if (!m_inst)
		m_inst = new GameManager();

	return m_inst;
}

void GameManager::Run()
{
	if (Init() != 0)
		return;

	MainLoop();
}

void GameManager::MainLoop()
{
	uint64_t current = SDL_GetTicks();
	uint64_t last = current;

	while (isRunning) {
		uint64_t start = SDL_GetPerformanceCounter();

		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				isRunning = false;
			}

			HandleEvent(event);
		}

		uint64_t end = SDL_GetPerformanceCounter();
		float elapsed = (float)(end - start) / (float)SDL_GetPerformanceFrequency();

		if (elapsed < TARGET_FRAME_RATE) {
			SDL_Delay((uint32_t)((TARGET_FRAME_RATE - elapsed) * 1000.f));
		}

		current = SDL_GetTicks();
		dt = (current - last) / 1'000.f;

		last = current;

		Update(); 
		Draw();

		mouse_pressed_once = false;
	}

	UnInit();
}

int GameManager::Init()
{
	srand(static_cast<unsigned int>(time(nullptr)));

	if (!SDL_Init(SDL_INIT_VIDEO)) {
		fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
		return EXIT_FAILURE;
	}

	window = SDL_CreateWindow(
		"Lenia",
		WINDOW_WIDTH,
		WINDOW_HEIGHT,
		0
	);

	if (window == NULL) {
		fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
		SDL_Quit();
		return EXIT_FAILURE;
	}

	renderer = SDL_CreateRenderer(
		window,
		NULL
	);

	if (renderer == NULL) {
		fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());

		SDL_DestroyWindow(window);
		SDL_Quit();

		return EXIT_FAILURE;
	}

	texture = SDL_CreateTexture(
		renderer,
		SDL_PIXELFORMAT_RGB565,
		SDL_TEXTUREACCESS_STREAMING,
		GRID_WIDTH,
		GRID_HEIGHT
	);

	SDL_Surface* surface = SDL_LoadPNG("../../../../res/sprites/circle_slider.png");
	if (!surface) {
		SDL_Log("Chargement du PNG : %s", SDL_GetError());
	}
	else {
		circle_tex = SDL_CreateTextureFromSurface(renderer, surface);
		SDL_DestroySurface(surface);
		if (!circle_tex) {
			SDL_Log("Creation de la texture : %s", SDL_GetError());
		}
	}

	SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

	if (texture == NULL) {
		fprintf(stderr, "SDL_CreateTexture failed: %s\n", SDL_GetError());

		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();

		return EXIT_FAILURE;
	}

	text_engine = TTF_CreateRendererTextEngine(renderer);

	game_panel->Init();

	return 0;
}

void GameManager::HandleEvent(const SDL_Event& event)
{
	if (event.type == SDL_EVENT_QUIT)
	{
		isRunning = false;
		return;
	}
	
	SDL_GetMouseState(&mouseX, &mouseY);

	if (event.type == SDL_EVENT_KEY_DOWN)
	{
		if (event.key.key == SDLK_R)
		{
			if(game_panel->edit_scripted_type == SCRIPT_NONE)
				RecenterPlane();
		}
	}

	if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
	{
		game_panel->StopWriting();
		mouse_pressed = true;
		mouse_pressed_once = true;
	}

	if (event.type == SDL_EVENT_MOUSE_BUTTON_UP)
	{
		mouse_pressed = false;
	}

	if (event.type == SDL_EVENT_MOUSE_WHEEL)
	{
		float zoom_amount = event.wheel.y * scale_zoom;

		plane.w = std::clamp(plane.w + zoom_amount, 200.f, (float)INT_MAX);
		plane.h = plane.w;

		if (plane.w > 200.f)
		{
			plane.x -= zoom_amount * 0.5f;
			plane.y -= zoom_amount * 0.5f;
		}
	}

	game_panel->Update(mouseX, mouseY, event);
}

void GameManager::Update()
{
	if (delay_name < 0)
	{
		delay_name = 1.f;

		window_name = "Lenia : " + std::to_string((1.f / dt)) + " FPS";
		SDL_SetWindowTitle(window, window_name.data());
	}

	delay_name -= dt;

	if(game_panel->edit_scripted_type == SCRIPT_NONE)
		HandleKeyPressed();

	game_panel->Update(mouseX, mouseY);

	grid->Update();

	if (mouse_pressed)
		DrawBrush();
}

void GameManager::Draw()
{
	SDL_UpdateTexture(
		texture,
		NULL,
		GameManager::Get()->grid->GetPixels().data(),
		(int)(GRID_WIDTH * sizeof(Pixel))
	);

	SDL_SetRenderDrawColor(renderer, 40, 40, 80, 255);
	SDL_RenderClear(renderer);

	SDL_RenderTexture(renderer, texture, NULL, &plane);

	game_panel->Draw(renderer);

	SDL_RenderPresent(renderer);
}

void GameManager::HandleKeyPressed()
{
	SDL_PumpEvents(); 

	const bool* keystate = SDL_GetKeyboardState(nullptr);

	HandleMovements(keystate);
}

void GameManager::UnInit()
{
	game_panel->UnInit();

	delete game_panel;

	delete grid;

	TTF_CloseFont(font);

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	TTF_Quit();
	SDL_Quit();
}

void GameManager::DrawBrush()
{
	if (SDL_GetMouseFocus() != window)
		return;

	if (mouseX < 0.f || mouseY < 0.f || mouseX > static_cast<float>(WINDOW_HEIGHT) || mouseY > static_cast<float>(WINDOW_HEIGHT))
		return;

	float localX = mouseX - plane.x;
	float localY = mouseY - plane.y;

	if (localX < 0.0f || localY < 0.0f || localX >= plane.w || localY >= plane.h)
		return;

	uint16_t x = static_cast<uint16_t>((localX / plane.w) * GRID_WIDTH);
	uint16_t y = static_cast<uint16_t>((localY / plane.h) * GRID_HEIGHT);

	if (x >= GRID_WIDTH)
		x = GRID_WIDTH - 1;
	if (y >= GRID_HEIGHT) 
		y = GRID_HEIGHT - 1;

	grid->SetDrawValues(x, y);
}

void GameManager::HandleMovements(const bool* keystate)
{
	moveX = 0, moveY = 0;

	if (keystate[SDL_SCANCODE_LEFT] || keystate[SDL_SCANCODE_A])
		moveX += 1;

	if (keystate[SDL_SCANCODE_RIGHT] || keystate[SDL_SCANCODE_D])
		moveX -= 1;

	if (keystate[SDL_SCANCODE_UP] || keystate[SDL_SCANCODE_W])
		moveY += 1;

	if (keystate[SDL_SCANCODE_DOWN] || keystate[SDL_SCANCODE_S])
		moveY -= 1;

	plane.x += moveX * move_speed * dt;
	plane.y += moveY * move_speed * dt;
}

void GameManager::RecenterPlane()
{
	plane = { 0.f, 0.f, WINDOW_HEIGHT, WINDOW_HEIGHT };
}

SDL_Window* GameManager::GetWindow()
{
	return window;
}
