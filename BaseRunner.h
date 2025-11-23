#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "MyTextureDisplay.h"
#include "MyProgressBar.h"
#include "AGameObject.h"
using namespace std;
class BaseRunner : private sf::NonCopyable
{
public:
	static const sf::Time	TIME_PER_FRAME;
	static const int WINDOW_WIDTH = 1920 * 0.8; //default 1920
	static const int WINDOW_HEIGHT = 1080 * 0.8; //default 1080

	BaseRunner();
	void run();

	static BaseRunner* getInstance();
	float getFPS();

	MyProgressBar* getProgressBar() { return this->progressBar; }
	void disableLoadingObjects();


private:
	static BaseRunner* sharedInstance;
	sf::RenderWindow window;

	MyTextureDisplay* display = nullptr;
	MyProgressBar* progressBar = nullptr;
	std::vector<AGameObject*> loadingObjects;

	float fps;

	void render();
	void processEvents();
	void update(sf::Time elapsedTime);
};


