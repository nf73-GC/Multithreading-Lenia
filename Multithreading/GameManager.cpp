#include "GameManager.h"

GameManager* GameManager::m_inst = nullptr;

GameManager* GameManager::Get()
{
	if (!m_inst)
		m_inst = new GameManager();

	return m_inst;
}
