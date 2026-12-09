#include "GameManager.h"

GameManager* GameManager::m_inst = nullptr;

GameManager::GameManager()
{
	plane = { (WINDOW_WIDTH - WINDOW_HEIGHT) * 0.5f, 0.f, WINDOW_HEIGHT, WINDOW_HEIGHT };

	Kernel::influence_range = 10;
	Kernel::skeleton = { 1.f };

	const int alpha = 4;

	Kernel::shell = [&](float r) -> float
		{
			return std::exp(alpha - (alpha / (4 * r * (1 - r))));
		};

	Kernel::growth = [&](float u, float mu, float sigma) -> float
		{
			return 2.f * std::exp(-((u - mu) * (u - mu)) / (2.f * sigma * sigma)) - 1.f;
		};

	grid.Init();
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
	std::chrono::steady_clock::time_point last = std::chrono::steady_clock::now();
	std::chrono::steady_clock::time_point current = last;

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

		current = std::chrono::steady_clock::now();
		dt = std::chrono::duration_cast<std::chrono::milliseconds>(current - last).count() / 1'000.f;
		last = current;

		std::cout << 1.f / dt << " FPS" << std::endl;

		Update(FIXED_DT);
		Draw();
	}

	UnInit();
}

int GameManager::Init()
{
	srand(time(nullptr));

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
		SDL_PIXELFORMAT_RGBA128_FLOAT,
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
		if (event.key.key == SDLK_F5)
		{
			grid.InitAsNoise();
			return;
		}

		int factor = 0;

		if (event.key.key == SDLK_Z)
			factor = 1;
		else if (event.key.key == SDLK_S)
			factor = -1;

		if (factor != 0)
		{
			plane.w += factor * size_add;
			plane.h += factor * size_add;

			plane.x -= factor * size_add * 0.5f;
			plane.y -= factor * size_add * 0.5f;
		}

		int moveX = 0, moveY = 0;

		if (event.key.key == SDLK_LEFT)
			moveX -= 1;
		if (event.key.key == SDLK_RIGHT)
			moveX += 1;
		if (event.key.key == SDLK_UP)
			moveY -= 1;
		if (event.key.key == SDLK_DOWN)
			moveY += 1;

		plane.x += moveX * move_speed;
		plane.y += moveY * move_speed;
	}
}

void GameManager::Update(float dt)
{
	//Camera move

	grid.UpdateCells(dt);
	grid.UpdatePixels();
}

void GameManager::Draw()
{
	SDL_UpdateTexture(
		texture,
		NULL,
		GameManager::Get()->grid.GetPixels().data(),
		(int)(GRID_WIDTH * sizeof(Pixel))
	);

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderClear(renderer);
	SDL_RenderTexture(renderer, texture, NULL, &GameManager::Get()->plane);
	SDL_RenderPresent(renderer);
}

void GameManager::UnInit()
{
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}
