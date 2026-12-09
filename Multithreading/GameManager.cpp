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
	grid.UpdateCells(dt);
	grid.UpdatePixels();
}