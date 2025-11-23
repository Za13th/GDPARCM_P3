#include "TextureDisplay.h"
#include <iostream>
#include "TextureManager.h"
#include "BaseRunner.h"
#include "GameObjectManager.h"
#include "IconObject.h"

#include <semaphore>


TextureDisplay::TextureDisplay(): AGameObject("TextureDisplay")
{
	
}

void TextureDisplay::initialize()
{
	this->threadPool->startScheduling();
}

void TextureDisplay::processInput(sf::Event event)
{
	
}


void TextureDisplay::update(sf::Time deltaTime)
{
	//this->ticks += BaseRunner::TIME_PER_FRAME.asMilliseconds();
	
	this->ticks += deltaTime.asMilliseconds();

	//<code here for spawning icon object periodically>
	if(this->ticks >= this->STREAMING_LOAD_DELAY)
	{
		this->startedStreaming = true;

		if(this->streamingType == SINGLE_STREAM)
		{
			static int totalStreamed = 0;

			if (totalStreamed == 479)
				totalStreamed = 0;

			//TextureManager::getInstance()->loadSingleStreamAsset(totalStreamed);
			//this->spawnObject();

			LoadAssetThread* asset = new LoadAssetThread(totalStreamed, this);
			threadPool->scheduleTask(asset);
			//loadThread->start();

			totalStreamed++;
			
			this->ticks = 0.0f; //reset ticks
		}
		else if (this->streamingType == BATCH_LOAD)
		{
			static int imageIndex = 0; //counter (this fixes the repeating images issue)

			if (limit < 480) //if the current limit is less than the total number of images
			{
				for (; imageIndex < limit; imageIndex++) //schedule all the tasks for the current batch
				{
					LoadAssetThread* asset = new LoadAssetThread(imageIndex, this);
					threadPool->scheduleTask(asset);
				}
				limit += 28; // afterwards, prepare the limit for the next batch
			} 

			this->ticks = 0.0f; //reset ticks

		}
		
	}
}

void TextureDisplay::onFinishedExecution()
{
	this->spawnObject();
}

void TextureDisplay::spawnObject()
{
		guard.lock();
		String objectName = "Icon_" + to_string(this->iconList.size());
		IconObject* iconObj = new IconObject(objectName, this->iconList.size());
		this->iconList.push_back(iconObj);

		//set position
		int IMG_WIDTH = 68 * 0.8f; int IMG_HEIGHT = 68 * 0.8f;
		float x = this->columnGrid * IMG_WIDTH;
		float y = this->rowGrid * IMG_HEIGHT;
		iconObj->setPosition(x, y);

		std::cout << "Set position: " << x << " " << y << std::endl;

		this->columnGrid++;
		if (this->columnGrid == this->MAX_COLUMN)
		{
			this->columnGrid = 0;
			this->rowGrid++;
		}
		GameObjectManager::getInstance()->addObject(iconObj);
		guard.unlock();
}
