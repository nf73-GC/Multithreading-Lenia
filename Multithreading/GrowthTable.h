#ifndef GROWTH_TABLE_H
#define GROWTH_TABLE_H

#include <vector>

class GrowthTable
{
public:
	GrowthTable(int tableSize = 8192);
	
	float GetValue(float u);
	void UpdateValues();

private:
	float m_unit;
	int m_tableEndIndex;
	std::vector<float> m_table;
};

#endif