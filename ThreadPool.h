#pragma once
#include "IETThread.h"
#include "WorkerThread.h"
#include "IWorkerAction.h"

#include <queue>
#include <unordered_map>
class ThreadPool: public IETThread, public IEFinishedTask
{
public:
	ThreadPool(int _workerCount);
	~ThreadPool();

	void startScheduling();
	void stopScheduling();

	void scheduleTask(IWorkerAction* _task);

	int getWorkerCount() const { return this->workerCount; }

private:
	void run() override;
	void onFinishedTask(int id) override;

	bool isRunning = false;
	int workerCount = 5;

	std::queue<IWorkerAction*> pendingTasks;
	std::unordered_map<int, WorkerThread*> activeThreads;
	std::queue<WorkerThread*> inactiveThreads;


};

