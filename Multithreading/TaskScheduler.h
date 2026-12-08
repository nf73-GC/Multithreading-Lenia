#pragma once
#include <map>
#include <vector>
#include <memory>
#include <atomic>
#include <mutex>

#include "Worker.h"
#include "Task.h"

class TaskScheduler
{
public:
	TaskScheduler();
	~TaskScheduler();

	void Execute();
	void ExecuteAndWait();

	bool IsExecutingTasks();

	bool AddTask(Task&& task, int priority = 0);
	bool AddTasks(std::vector<Task>&& tasks, int priority = 0);

private:
	std::pair<int, int> TryStealTask(int workerIndex);
	void NotifySleepingWorker();

	void DispatchTasks();
private:
	std::atomic<uint64_t> alignas(64) m_isExecutingTasks = { 0 };
	std::atomic<uint64_t> alignas(64) m_sleepingWorkers = { 0 };

	std::mutex m_sleepingWorkersMutex;

	std::map<int, std::vector<Task>>::iterator m_mapIterator;
	std::map<int, std::vector<Task>> m_priorityTaskMap;
	std::vector<std::unique_ptr<Worker>> m_workers;

	friend class Worker;
};

