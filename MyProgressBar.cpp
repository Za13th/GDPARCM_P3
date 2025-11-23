#include "MyProgressBar.h"
#include "BaseRunner.h"

MyProgressBar::MyProgressBar(): AGameObject("ProgressBar")
{
    fullBar = new sf::RectangleShape();
    progressBar = new sf::RectangleShape();
	text = new sf::Text();
}

void MyProgressBar::initialize()
{
    int WINDOW_WIDTH = 1920 * 0.8;
    int WINDOW_HEIGHT = 1080 * 0.8;

    this->posX = 153;
    this->posY = WINDOW_HEIGHT - 200;

    fullBar->setSize(sf::Vector2f(1228, 50));
    fullBar->setPosition(posX, posY);
    fullBar->setFillColor(sf::Color(100, 100, 100));

    progressBar->setSize(sf::Vector2f(1228 * progress, 50));
    progressBar->setPosition(posX, posY);
    progressBar->setFillColor(sf::Color(0, 255, 0));

    sf::Font* font = new sf::Font();
    font->loadFromFile("Media/Sansation.ttf");

    this->text = new sf::Text();
    this->text->setString("Press Enter to Showcase Assets.");
    this->text->setFont(*font);
    this->text->setPosition(1228 / 2 - fullBar->getPosition().x + 80, fullBar->getPosition().y);
    this->text->setOutlineColor(sf::Color(1.0f, 1.0f, 1.0f));
    this->text->setOutlineThickness(2.5f);
    this->text->setCharacterSize(35);
}

void MyProgressBar::processInput(sf::Event event) 
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && progress >= 0.90f)
	{
		BaseRunner::getInstance()->disableLoadingObjects();
	}
}

void MyProgressBar::update(sf::Time deltaTime) 
{
    fullBar->setSize(sf::Vector2f(1228, 50));
    fullBar->setPosition(posX, posY);
    fullBar->setFillColor(sf::Color(100, 100, 100));

    progressBar->setSize(sf::Vector2f(1228 * progress, 50));
    progressBar->setPosition(posX, posY);
    progressBar->setFillColor(sf::Color(0, 255, 0)); 
}

void MyProgressBar::draw(sf::RenderWindow* targetWindow)
{
    AGameObject::draw(targetWindow);

    targetWindow->draw(*this->fullBar);
    targetWindow->draw(*this->progressBar);


    if(progress >= 0.98f)
    targetWindow->draw(*this->text);

}

void MyProgressBar::incrementProgress()
{
    progress += 0.09f;
	if (progress > 0.98f)
		progress = 1.0f; 
	
}

float MyProgressBar::getProgress() const {
    return progress;
}
