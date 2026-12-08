#include "Task.h"

Task::Task()
{
}

bool Task::CanBeExecuted()
{
	return m_function != nullptr;
}

void Task::Execute()
{
	if (CanBeExecuted())
		m_function();
}
