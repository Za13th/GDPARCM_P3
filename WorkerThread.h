#pragma once
#include "IWorkerAction.h"
#include "IETThread.h"

class IEFinishedTask
{
public:
	virtual void onFinishedTask(int id) = 0;
};

class WorkerThread : public IETThread
{
public:
	WorkerThread(int _id, IEFinishedTask* callback);
	~WorkerThread();

	void AssignTask(IWorkerAction* _task);
	int getID() { return this->id; };

private:
	void run() override;

	int id;
	IEFinishedTask* onDone = nullptr;
	IWorkerAction* task;
};

