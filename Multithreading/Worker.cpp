#include "Worker.h"
#include "TaskScheduler.h"
#include <iostream>

Worker::Worker(TaskScheduler* scheduler, int index)
{
	if (scheduler == nullptr)
		throw std::runtime_error("please define a scheduler");

	m_workerIndex = index;
	m_scheduler = scheduler;
}

void Worker::SetTasks(std::vector<Task>* tasks, int taskIndex, int taskCount)
{
	m_tasks = tasks;
	m_nextIndexTask = taskIndex;
	m_taskCount = taskCount;
}

void Worker::WakeUp()
{
	m_sleeping.store(0);
	m_sleeping.notify_one();
}

void Worker::Start()
{
	m_stop.store(0);
	m_sleeping.store(1);
	m_thread = std::thread(&Worker::Run, this);
}

void Worker::Stop()
{
	m_stop.store(1);
	WakeUp();
}

void Worker::Join()
{
	if (m_thread.joinable())
		m_thread.join();
}

std::pair<int, int> Worker::TryStealTask()
{
	m_taskIndexMutex.lock();
	if (m_taskCount == 0)
	{
		m_taskIndexMutex.unlock();
		return { -1 , 0 };
	}

	int halfCount = (m_taskCount + 1) / 2;
	m_taskCount -= halfCount;
	int index = m_nextIndexTask + m_taskCount;
	m_taskIndexMutex.unlock();

	return { index, halfCount };
}

void Worker::Run()
{
	while (true)
	{
		if (m_sleeping.load(std::memory_order_acquire) && !m_stop.load(std::memory_order_acquire))
			m_sleeping.wait(1);

		if (m_stop.load(std::memory_order_acquire))
			break;

		m_taskIndexMutex.lock();
		int taskIndex = -1;
		if (m_taskCount == 0)
		{
			m_taskIndexMutex.unlock();
			std::pair<int, int> stealedTask = m_scheduler->TryStealTask(m_workerIndex);
			if (stealedTask.second == 0)
			{
				m_sleeping.store(1,std::memory_order_release);
				m_scheduler->NotifySleepingWorker();
				continue;
			}

			m_taskIndexMutex.lock();
			m_nextIndexTask = stealedTask.first + 1;
			m_taskCount = stealedTask.second - 1;
			m_taskIndexMutex.unlock();
			taskIndex = stealedTask.first;
		}
		else
		{
			taskIndex = m_nextIndexTask++;
			m_taskCount--;
			m_taskIndexMutex.unlock();
		}

		Task& task = (*m_tasks)[taskIndex];
		if (!task.CanBeExecuted())
			continue;

		try
		{
			task.Execute();
		}
		catch (const std::exception& e)
		{
			std::cerr << "Exception: " << e.what() << '\n';
		}
		catch (...)
		{
			std::cerr << "Unknown exception\n";
		}
	}
}
