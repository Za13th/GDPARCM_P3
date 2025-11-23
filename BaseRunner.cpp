#include "BaseRunner.h"
#include "GameObjectManager.h"
#include "BGObject.h"
#include "TextureManager.h"
//#include "TextureDisplay.h"
#include "FPSCounter.h"
#include "MyTextObject.h"
#include "MyBouncingBall.h"


const float FRAME_RATE = 60.0f;
/// <summary>
/// This demonstrates a running parallax background where after X seconds, a batch of assets will be streamed and loaded.
/// </summary>
const sf::Time BaseRunner::TIME_PER_FRAME = sf::seconds(1.0f / FRAME_RATE);
BaseRunner* BaseRunner::sharedInstance = NULL;

BaseRunner::BaseRunner() :
	window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "GDPARCM: P3", sf::Style::Close) {
	//load initial textures
	TextureManager::getInstance()->loadFromAssetList();


	window.setFramerateLimit(FRAME_RATE); //limits frames to 60FPS 


	//TextureDisplay* display = new TextureDisplay();
	//GameObjectManager::getInstance()->addObject(display);

		//load objects
	BGObject* bgObject = new BGObject("BGObject");
	GameObjectManager::getInstance()->addObject(bgObject);
	//this->loadingObjects.push_back(bgObject);

	MyBouncingBall* bouncingBall = new MyBouncingBall();
	GameObjectManager::getInstance()->addObject(bouncingBall);
	this->loadingObjects.push_back(bouncingBall);

	MyTextObject* loadingText = new MyTextObject();
	loadingText->getText()->setString("Loading Progress:");
	loadingText->getText()->setPosition(153, WINDOW_HEIGHT - 250);
	GameObjectManager::getInstance()->addObject(loadingText);
	this->loadingObjects.push_back(loadingText);

	MyTextObject* hintText = new MyTextObject();
	hintText->getText()->setString("Try using the WASD keys while waiting.");
	hintText->getText()->setOrigin(hintText->getText()->getLocalBounds().width / 2, hintText->getText()->getLocalBounds().height / 2);
	hintText->getText()->setPosition(WINDOW_WIDTH/2, WINDOW_HEIGHT/2);
	GameObjectManager::getInstance()->addObject(hintText);
	this->loadingObjects.push_back(hintText);

	this->progressBar = new MyProgressBar();
	GameObjectManager::getInstance()->addObject(this->progressBar);
	this->loadingObjects.push_back(this->progressBar);

	this->display = new MyTextureDisplay();
	GameObjectManager::getInstance()->addObject(this->display);

	FPSCounter* fpsCounter = new FPSCounter();
	GameObjectManager::getInstance()->addObject(fpsCounter);


}

BaseRunner* BaseRunner::getInstance()
{
	if (sharedInstance == NULL)
	{
		sharedInstance = new BaseRunner();
	}

	return sharedInstance;
}

void BaseRunner::run() {
	sf::Clock clock;
	sf::Time timeSinceLastUpdate = sf::Time::Zero;
	while (this->window.isOpen())
	{
		sf::Time elapsedTime = clock.restart();
		timeSinceLastUpdate += elapsedTime;
		while (timeSinceLastUpdate > TIME_PER_FRAME)
		{
			timeSinceLastUpdate -= TIME_PER_FRAME;

			processEvents();
			//update(TIME_PER_FRAME);
			update(elapsedTime);
		}

		render();

		fps = 1.0f / elapsedTime.asSeconds();
	}
}

void BaseRunner::processEvents()
{
	sf::Event event;
	if (this->window.pollEvent(event)) {
		switch (event.type) {
		
		default: GameObjectManager::getInstance()->processInput(event); break;
		case sf::Event::Closed:
			this->window.close();
			break;

		}
	}
}

void BaseRunner::update(sf::Time elapsedTime) {
	GameObjectManager::getInstance()->update(elapsedTime);
}

void BaseRunner::render() {
	this->window.clear();
	GameObjectManager::getInstance()->draw(&this->window);
	this->window.display();
}

float BaseRunner::getFPS()
{
	return fps;
}

void BaseRunner::disableLoadingObjects()
{
	for (AGameObject* obj : this->loadingObjects)
	{
		obj->setActive(false);
	}

	this->display->setIconActive();
}