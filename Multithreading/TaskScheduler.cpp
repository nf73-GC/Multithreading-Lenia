#include "TaskScheduler.h"

TaskScheduler::TaskScheduler()
{
	unsigned int n = std::thread::hardware_concurrency();
	if (n == 0)
		n = 1;
	n = 1;
	m_workers.reserve(n);
	for (unsigned int i = 0; i < n; ++i)
		m_workers.push_back(std::make_unique<Worker>(this, i));

	for (size_t i = 0; i < m_workers.size(); i++)
	{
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
	if (m_isExecutingTasks.load() == 1)
		return;

	m_isExecutingTasks.store(1);
	m_mapIterator = m_priorityTaskMap.begin();
	DispatchTasks();
}

void TaskScheduler::ExecuteAndWait()
{
	if (m_isExecutingTasks.load() == 0)
		Execute();

	m_isExecutingTasks.wait(1);
}

bool TaskScheduler::SetTasks(std::vector<Task>* tasks, int priority)
{
	if (m_isExecutingTasks.load() == 1)
		return false;

	if (tasks == nullptr)
		return false;

	m_priorityTaskMap[priority] = tasks;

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
	m_sleepingWorkersMutex.lock();
	uint64_t sleepingWorkers = m_sleepingWorkers.fetch_add(1) + 1;
	m_sleepingWorkersMutex.unlock();

	if (sleepingWorkers == m_workers.size() && m_isExecutingTasks.load() == 1)
		DispatchTasks();
}

void TaskScheduler::DispatchTasks()
{
	std::vector<Task>* tasks = nullptr;
	while (tasks == nullptr)
	{

		if (m_mapIterator == m_priorityTaskMap.end())
		{
			m_priorityTaskMap.clear();
			m_isExecutingTasks.store(0);
			m_isExecutingTasks.notify_one();
			return;
		}

		tasks = m_mapIterator->second;
		m_mapIterator++;
	}


	size_t workerCount = m_workers.size();
	size_t taskCount = tasks->size();
	size_t taskIndex = 0;

	size_t baseCount = taskCount / workerCount;
	size_t baseRemainder = taskCount % workerCount;

	for (size_t i = 0; i < workerCount; i++)
	{
		size_t remainder = i < baseRemainder ? 1 : 0;
		size_t workerTaskCount = baseCount + remainder;
		m_workers[i]->SetTasks(tasks, static_cast<int>(taskIndex), static_cast<int>(workerTaskCount));
		taskIndex += workerTaskCount;
	}

	m_sleepingWorkersMutex.lock();
	for (size_t i = 0; i < m_workers.size(); i++)
	{
		m_workers[i]->WakeUp();
	}
	m_sleepingWorkers.store(0);
	m_sleepingWorkersMutex.unlock();
}
