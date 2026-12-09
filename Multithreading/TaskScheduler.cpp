#include "TaskScheduler.h"

TaskScheduler::TaskScheduler()
{
	unsigned int threadNumber = std::thread::hardware_concurrency();
	if (threadNumber == 0)
		threadNumber = 1;

	m_workers.reserve(threadNumber);
	for (unsigned int i = 0; i < threadNumber; ++i)
	{
		m_workers.push_back(std::make_unique<Worker>(this, i));
		m_workers[i]->Start();
	}
}

TaskScheduler::~TaskScheduler()
{
	for (size_t i = 0; i < m_workers.size(); i++)
	{
		m_workers[i]->Stop();
	}

	for (size_t i = 0; i < m_workers.size(); i++)
	{
		m_workers[i]->Join();
	}
}

void TaskScheduler::Execute()
{
	uint64_t attendu = 0;
	if (m_isExecutingTasks.compare_exchange_strong(attendu, 1,std::memory_order_release,std::memory_order_acquire) == false)
		return;

	m_mapIterator = m_priorityTaskMap.begin();
	DispatchTasks();
}

void TaskScheduler::ExecuteAndWait()
{
	Execute();
	m_isExecutingTasks.wait(1);
}

bool TaskScheduler::SetTasks(std::vector<Task>* tasks, int priority)
{
	if (tasks == nullptr)
		return false;

	if (m_isExecutingTasks.load(std::memory_order_acquire) == 1)
		return false;

	std::vector<std::pair<int, int>> taskDistribution = CreateTaskDistribution(tasks->size());
	m_priorityTaskMap[priority] = { tasks, std::move(taskDistribution) };

	return true;
}

bool TaskScheduler::ClearTasks()
{
	if (m_isExecutingTasks.load(std::memory_order_acquire) == 1)
		return false;

	m_priorityTaskMap.clear();
	return true;
}

std::pair<int, int> TaskScheduler::TryStealTask(int workerIndex)
{
	size_t n = m_workers.size();
	for (size_t k = 1; k < n; ++k)
	{
		size_t victim = (static_cast<size_t>(workerIndex) + k) % n;
		std::pair<int, int> r = m_workers[victim]->TryStealTask();
		if (r.second != 0)
			return r;
	}
	return { -1, 0 };
}

void TaskScheduler::NotifySleepingWorker()
{
	uint64_t sleepingWorkers = m_sleepingWorkers.fetch_add(1,std::memory_order_acq_rel) + 1;

	if (sleepingWorkers == m_workers.size())
		DispatchTasks();
}

void TaskScheduler::DispatchTasks()
{
	std::vector<Task>* tasks = nullptr;

	if (m_mapIterator == m_priorityTaskMap.end())
	{
		m_isExecutingTasks.store(0, std::memory_order_release);
		m_isExecutingTasks.notify_one();
		return;
	}

	std::vector<std::pair<int, int>>& taskDistribution = m_mapIterator->second.second;
	tasks = m_mapIterator->second.first;
	m_mapIterator++;

	for (size_t i = 0; i < m_workers.size(); i++)
	{
		std::pair<int, int>& taskIndexCount = taskDistribution[i];
		m_workers[i]->SetTasks(tasks, taskIndexCount.first, taskIndexCount.second);
	}

	m_sleepingWorkers.store(0, std::memory_order_release);

	for (size_t i = 0; i < m_workers.size(); i++)
	{
		m_workers[i]->WakeUp();
	}
}

std::vector<std::pair<int, int>> TaskScheduler::CreateTaskDistribution(size_t taskCount)
{
	std::vector<std::pair<int, int>> taskDistribution;

	size_t workerCount = m_workers.size();
	size_t taskIndex = 0;

	size_t baseCount = taskCount / workerCount;
	size_t baseRemainder = taskCount % workerCount;

	for (size_t i = 0; i < workerCount; i++)
	{
		size_t remainder = i < baseRemainder ? 1 : 0;
		size_t workerTaskCount = baseCount + remainder;
		taskDistribution.push_back({ static_cast<int>(taskIndex), static_cast<int>(workerTaskCount) });
		taskIndex += workerTaskCount;
	}

	return taskDistribution;
}
