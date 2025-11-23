#pragma once
#include <iostream>
#include "IExecutionEvent.h"
class ThreadHandler :public IExecutionEvent
{
public:
	bool threadDone = false;

	ThreadHandler() {};
	~ThreadHandler() {};
	virtual void onFinishedExecution() override {
		std::cout << "Thread is done\n";
		threadDone = true;
	};
};

