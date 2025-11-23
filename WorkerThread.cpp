#include "WorkerThread.h"

WorkerThread::WorkerThread(int _id, IEFinishedTask* callback)
{
	this->id = _id;
	this->onDone = callback;
}

WorkerThread::~WorkerThread()
{

}

void WorkerThread::AssignTask(IWorkerAction* _task)
{
	this->task = _task;
}


void WorkerThread::run()
{
	if (task != nullptr)
	{
		task->onStartTask();
	}

	if (onDone != nullptr)
	{
		onDone->onFinishedTask(this->id);
	}
}


