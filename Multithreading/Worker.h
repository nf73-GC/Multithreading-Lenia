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
	std::thread m_thread;

	std::atomic<uint64_t> m_sleeping = { 1 };
	std::atomic<uint64_t> m_stop = { 0 };

	TaskScheduler* m_scheduler = nullptr;

	std::vector<Task>* m_tasks = nullptr;
	int m_nextIndexTask = 0;
	int m_taskCount = 0;
	std::mutex m_taskIndexMutex;

	int m_workerIndex = 0;
};