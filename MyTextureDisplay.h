#pragma once
#include "AGameObject.h"
#include "LoadAssetThread.h"
#include <mutex>

#include "ThreadPool.h"
class IconObject;
/// <summary>
/// Class that deals with displaying of streamed textures
/// </summary>
class MyTextureDisplay : public AGameObject, public IExecutionEvent
{
public:
	MyTextureDisplay();
	void initialize();
	void processInput(sf::Event event);
	void update(sf::Time deltaTime);

	void onFinishedExecution() override;
	
	void setIconActive();

	int iconCount = 0;
private:
	typedef std::vector<IconObject*> IconList;
	IconList iconList;

	ThreadPool* threadPool = new ThreadPool(3); //3 worker threads max


	enum StreamingType { BATCH_LOAD = 0, SINGLE_STREAM = 1 };
	const float STREAMING_LOAD_DELAY = 500.0f; //default = 2000.0f
	const StreamingType streamingType = SINGLE_STREAM;
	float ticks = 0.0f;
	bool startedStreaming = false;

	int columnGrid = 0; int rowGrid = 0;
	
	const int MAX_COLUMN = 5; //default 28
	const int MAX_ROW = 3;

	void spawnObject();

	std::mutex guard;

	int limit = 28; // number of images to load for the current batch (currently loads per row)
};

