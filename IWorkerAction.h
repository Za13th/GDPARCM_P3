#pragma once

class IWorkerAction
{//Threads "run()" function
public:
	virtual void onStartTask() = 0;
};
