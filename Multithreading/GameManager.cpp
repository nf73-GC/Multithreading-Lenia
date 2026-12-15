#include "GameManager.h"
#include <SDL3/SDL_keyboard.h>
#include <string>
#include <algorithm>

#include "Grid.h"

GameManager* GameManager::m_inst = nullptr;

GameManager::GameManager()
{
	plane = { (WINDOW_WIDTH - WINDOW_HEIGHT) * 0.5f, 0.f, WINDOW_HEIGHT, WINDOW_HEIGHT };

	grid = new Grid();
	grid->fixed_dt = fixed_dt;
	grid->Init();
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

	SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

	if (texture == NULL) {
		fprintf(stderr, "SDL_CreateTexture failed: %s\n", SDL_GetError());

		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();

		return EXIT_FAILURE;
	}

	return 0;
}

void GameManager::HandleEvent(const SDL_Event& event)
{
	if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_KEY_DOWN && (event.key.key == SDLK_ESCAPE))
	{
		exit(0);
	}

	if (event.type == SDL_EVENT_KEY_DOWN)
	{
		if (HandleSimulationParams(event.key.key))
			DisplayData();
	}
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

	SDL_RenderClear(renderer);
	SDL_RenderTexture(renderer, texture, NULL, &GameManager::Get()->plane);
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
	system("cls");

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
