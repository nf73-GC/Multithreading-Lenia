#include "GameManager.h"

#include <SDL3/SDL_keyboard.h>

#include <string>
#include <algorithm>

#include "Grid.h"

#include "GamePanel.h"

GameManager* GameManager::m_inst = nullptr;

GameManager::GameManager()
{
	plane = { 0.f, 0.f, WINDOW_HEIGHT, WINDOW_HEIGHT };

	game_panel = new GamePanel();

	grid = new Grid();
	grid->fixed_dt = fixed_dt;
	grid->Init();

	if (!TTF_Init())
		std::cerr << "Error with TTF\n";

	font = TTF_OpenFont("../../../../res/fonts/ARIAL.TTF", 24.f);

	if (!font)
		std::cerr << "Error with font\n";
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

	DisplayData();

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

	circle_tex = SDL_LoadTexture(renderer, "../../../../res/sprites/circle.png");

	if (!circle_tex)
		std::cerr << "Circle texture couldn't be loaded\n";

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
	if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_KEY_DOWN && (event.key.key == SDLK_ESCAPE))
		exit(0);
	
	SDL_GetMouseState(&mouseX, &mouseY);

	if (event.type == SDL_EVENT_KEY_DOWN)
	{
		if (HandleSimulationParams(event.key.key))
			DisplayData();

		if (event.key.key == SDLK_M)
		{
			SDL_RenderDebugText(renderer, 0, 0, "Yo la team :3");
		}
	}

	if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
	{
		mouse_pressed = true;
		for (size_t i = 0; i < gui_boxes.size(); ++i)
		{
			if (gui_boxes[i].IsMouseColliding(mouseX, mouseY))
			{
				gui_boxes[i].OnClick();
			}
		}
	}

	if (event.type == SDL_EVENT_MOUSE_BUTTON_UP)
		mouse_pressed = false;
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

	HandleKeyPressed();

	game_panel->Update(mouseX, mouseY);

	if(!isPaused)
		grid->Update();
}

void GameManager::Draw()
{
	SDL_UpdateTexture(
		texture,
		NULL,
		GameManager::Get()->grid->GetPixels().data(),
		(int)(GRID_WIDTH * sizeof(Pixel))
	);

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderClear(renderer);

	SDL_RenderTexture(renderer, texture, NULL, &plane);

	game_panel->Draw(renderer);

	//static TTF_Text* t = TTF_CreateText(text_engine, font, "Bonjour", 7);
	//TTF_DrawRendererText(t, 0, 0);

	SDL_RenderPresent(renderer);
}

void GameManager::HandleKeyPressed()
{
	SDL_PumpEvents(); 

	const bool* keystate = SDL_GetKeyboardState(nullptr);

	if (HandleSimulationParams(keystate))
		DisplayData();

	HandleMovements(keystate);
}

void GameManager::UnInit()
{
	game_panel->UnInit();

	delete game_panel;

	delete grid;

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

bool GameManager::HandleSimulationParams(const bool* keystate)
{
	bool changed = true;

	if (keystate[SDL_SCANCODE_T])
		grid->fixed_dt += dt * 0.1f;
	else if (keystate[SDL_SCANCODE_Y])
		grid->fixed_dt -= dt * 0.1f;
	else if (keystate[SDL_SCANCODE_U])
		grid->fixed_dt = fixed_dt;
	else
		changed = false;

	return changed;
}

bool GameManager::HandleSimulationParams(SDL_Keycode key)
{
	bool changed = true;
	bool kernelChangedNeighbor = false;
	bool kernelChangedGrowth = false;

	if (key == SDLK_RETURN || key == SDLK_RETURN2)
		isPaused = !isPaused;

	else if (key == SDLK_W)
		DrawBrush();

	else if (key == SDLK_F5)
		grid->InitAsNoise(true);
	else if (key == SDLK_F6)
		grid->InitAsNoise(false);

	else if (key == SDLK_O)
	{
		Kernel::influence_range = std::clamp(Kernel::influence_range + 1, 1, CHUNK_SIZE);
		kernelChangedNeighbor = true;
	}
	else if (key == SDLK_P)
	{
		Kernel::influence_range = std::clamp(Kernel::influence_range - 1, 1, CHUNK_SIZE);
		kernelChangedNeighbor = true;
	}

	else if (key == SDLK_G)
	{
		Kernel::mu += 0.01f;
		kernelChangedGrowth = true;
	}
	else if (key == SDLK_H)
	{
		Kernel::mu -= 0.01f;
		kernelChangedGrowth = true;
	}

	else if (key == SDLK_B)
	{
		Kernel::sigma = std::clamp(Kernel::sigma + 0.001f, 0.001f, 1.f);
		kernelChangedGrowth = true;
	}
	else if (key == SDLK_N)
	{
		Kernel::sigma = std::clamp(Kernel::sigma - 0.001f, 0.001f, 1.f);
		kernelChangedGrowth = true;
	}
	else
		changed = false;

	grid->UpdateKernel(kernelChangedNeighbor, kernelChangedGrowth);

	return changed;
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
	zoom_factor = 0;

	if (keystate[SDL_SCANCODE_W])
		zoom_factor = 1;
	else if (keystate[SDL_SCANCODE_S])
		zoom_factor = -1;

	if (zoom_factor != 0)
	{
		float zoom_amount = zoom_factor * scale_zoom * dt;

		plane.w = std::clamp(plane.w + zoom_amount, 100.f, (float)INT_MAX);
		plane.h = plane.w;

		if (plane.w > 100.f)
		{
			plane.x -= zoom_amount * 0.5f;
			plane.y -= zoom_amount * 0.5f;
		}
	}

	moveX = 0, moveY = 0;

	if (keystate[SDL_SCANCODE_LEFT])
		moveX += 1;

	if (keystate[SDL_SCANCODE_RIGHT])
		moveX -= 1;

	if (keystate[SDL_SCANCODE_UP])
		moveY += 1;

	if (keystate[SDL_SCANCODE_DOWN])
		moveY -= 1;

	plane.x += moveX * move_speed * dt;
	plane.y += moveY * move_speed * dt;
}

void GameManager::DisplayData()
{
	std::cout << "\033[2J\033[H";

	std::string txt =
		"< Welcome to Lenia Simulation ! >\n"
		"General Controls | [ESCAPE] = Quit | [ENTER] = toggle Pause/Resume\n"
		"Noise Generation | [F5] = Perlin | [F6] = Snow\n"
		"Influence range (More -> less perfs) = " + std::to_string(Kernel::influence_range) + " | [O] = add | [P] = remove\n"
		"Fixed Deltatime = " + std::to_string(grid->fixed_dt) + " | [T] = add | [Y] = remove | [U] = reset \n"
		"mu = " + std::to_string(Kernel::mu) + " | [G] = add | [H] = remove\n"
		"sigma = " + std::to_string(Kernel::sigma) + " | [B] = add | [N] = remove\n";

	std::cout << txt;
}
