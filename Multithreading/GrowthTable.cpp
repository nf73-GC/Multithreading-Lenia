#include "GrowthTable.h"
#include "Kernel.h"
#include <algorithm>
#include <stdexcept>

GrowthTable::GrowthTable(int tableSize)
{
	if (tableSize < 2)
		throw std::runtime_error("table size should at least be 2");

	m_unit = 1.f / tableSize;
	m_table.resize(tableSize);
	m_tableEndIndex = static_cast<int>(m_table.size()) - 1;
}

float GrowthTable::GetValue(float u)
{
	u = std::clamp(u, 0.f, 1.f);

	float fIndex = u * static_cast<float>(m_table.size());
	int iIndex = static_cast<int>(fIndex);

	if (iIndex >= m_tableEndIndex)
		return m_table[m_tableEndIndex];
	if (iIndex < 0)
		return m_table[0];

	float ratio = fIndex - static_cast<float>(iIndex);
	float v0 = m_table[iIndex];
	float v1 = m_table[iIndex + 1];

	return v0 + ratio * (v1 - v0);
}

void GrowthTable::UpdateValues()
{
	lua_State* state = Kernel::GetLuaState();
	for (size_t i = 0; i < m_table.size(); i++)
	{
		m_table[i] = Kernel::Growth(static_cast<float>(i) * m_unit, state);
	}
}
