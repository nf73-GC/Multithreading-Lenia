#pragma once
#include <map>
#include <vector>
#include <memory>
#include <atomic>

#include "Worker.h"
#include "Task.h"

class TaskScheduler
{
public:
	TaskScheduler();
	~TaskScheduler();

	void Execute();
	void ExecuteAndWait();

	bool SetTasks(std::vector<Task>* tasks, int priority = 0);
	bool ClearTasks();

private:
	std::pair<int, int> TryStealTask(int workerIndex);
	void NotifySleepingWorker();

	void DispatchTasks();

	std::vector<std::pair<int, int>> CreateTaskDistribution(size_t taskCount);

private:
	std::atomic<uint64_t> alignas(64) m_isExecutingTasks = { 0 };
	std::atomic<uint64_t> alignas(64) m_sleepingWorkers = { 0 };

	std::map<int, std::pair<std::vector<Task>*, std::vector<std::pair<int, int>>>>::iterator m_mapIterator;
	std::map<int, std::pair<std::vector<Task>*, std::vector<std::pair<int, int>>>> m_priorityTaskMap;

	std::vector<std::unique_ptr<Worker>> m_workers;

	friend class Worker;
};

