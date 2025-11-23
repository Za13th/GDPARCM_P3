#include "ThreadPool.h"

ThreadPool::ThreadPool(int _workerCount)
{
	workerCount = _workerCount;

	for (int i = 0; i < workerCount; i++)
	{
		this->inactiveThreads.push(new WorkerThread(i, this));
	}
}

ThreadPool::~ThreadPool()
{

}

void ThreadPool::startScheduling()
{
	this->isRunning = true;
	this->start();
}

void ThreadPool::stopScheduling()
{
	this->isRunning = false;
}

void ThreadPool::scheduleTask(IWorkerAction* _task)
{
	this->pendingTasks.push(_task);
}

void ThreadPool::run()
{
	int i = 0;
	while (this->isRunning)
	{
		if (!this->pendingTasks.empty())
		{
			if (!this->inactiveThreads.empty())
			{
				WorkerThread* workerThread = this->inactiveThreads.front();
				this->inactiveThreads.pop();

				this->activeThreads[workerThread->getID()] = workerThread;

				IWorkerAction* task = this->pendingTasks.front();
				this->pendingTasks.pop();
				workerThread->AssignTask(task);

				workerThread->start();
			}
		}
	}
}

void ThreadPool::onFinishedTask(int id)
{
	if (this->activeThreads[id] != nullptr)
	{
		delete this->activeThreads[id];
		this->activeThreads.erase(id);

		this->inactiveThreads.push(new WorkerThread(id, this));
	}
}




