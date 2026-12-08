#pragma once
#include <functional>

class Task
{
public:
	template <typename Func, typename ...Args>
	Task(Func&& function, Args&&... args);
	Task();

	template <typename Func, typename ...Args>
	void SetFunction(Func&& function, Args&&... args);

	bool CanBeExecuted();
	void Execute();

private:
	std::function<void()> m_function;
};

#include "Task.inl"