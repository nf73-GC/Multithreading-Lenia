#pragma once
#include <atomic>
#include <thread>
#include <vector>
#include <mutex>

#include "Task.h"

class TaskScheduler;

class alignas(64) Worker
{
public:
	Worker(TaskScheduler* scheduler, int index);

	void SetTasks(std::vector<Task>* tasks, int taskIndex, int taskCount);
	void WakeUp();

	void Start();
	void Stop();
	void Join();

	std::pair<int, int> TryStealTask();

private:
	void Run();

private:
	TaskScheduler* m_scheduler = nullptr;
	int m_workerIndex = 0;

	std::thread m_thread;

	std::vector<Task>* m_tasks = nullptr;
	int m_nextIndexTask = 0;
	int m_taskCount = 0;
	std::mutex m_taskIndexMutex;

	std::atomic<uint64_t> alignas(64) m_sleeping = { 1 };
	std::atomic<uint64_t> alignas(64) m_stop = { 0 };
};