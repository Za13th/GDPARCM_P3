#include "LoadAssetThread.h"

LoadAssetThread::LoadAssetThread(int _id, IExecutionEvent* callback)
{
	this->id = _id;
	this->onFinished = callback;
}

void LoadAssetThread::onStartTask()
{
	TextureManager::getInstance()->loadSingleStreamAsset(this->id);
	this->onFinished->onFinishedExecution();
}

/*
void LoadAssetThread::run()
{
	TextureManager::getInstance()->loadSingleStreamAsset(this->id);
	this->onFinished->onFinishedExecution();

	delete this;
}
*/

