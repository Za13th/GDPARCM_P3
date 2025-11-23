#pragma once
#include "IETThread.h"
#include "IExecutionEvent.h"
class SampleThread : public IETThread
{
public:
	SampleThread() {};
	~SampleThread() {};

	void setData(int d) { this->data = d; };

	void setCallback(IExecutionEvent* callback) { this->onFinished = callback; };	

	bool isRunning = true;

private:
	std::string data = "Default";
	IExecutionEvent* onFinished = nullptr;

	void run() override
	{
		std::cout << "Thread started with data: " << this->data << "\n";

		isRunning = false;
		this->onFinished->onFinishedExecution();

		delete this;
	}

};

