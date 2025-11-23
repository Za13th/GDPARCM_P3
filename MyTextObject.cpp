#include <iostream>
#include "MyTextObject.h"
#include "BaseRunner.h"


MyTextObject::MyTextObject() : AGameObject("textObject")
{
	sf::Font* font = new sf::Font();
	font->loadFromFile("Media/Sansation.ttf");

	this->text = new sf::Text();
	this->text->setFont(*font);
	this->text->setPosition(BaseRunner::WINDOW_WIDTH / 2, BaseRunner::WINDOW_HEIGHT / 2);
	this->text->setOutlineColor(sf::Color(1.0f, 1.0f, 1.0f));
	this->text->setOutlineThickness(2.5f);
	this->text->setCharacterSize(35);
}

MyTextObject::~MyTextObject()
{
	delete this->text;
}

void MyTextObject::initialize()
{

}

void MyTextObject::processInput(sf::Event event)
{

}

void MyTextObject::update(sf::Time deltaTime)
{

}

void MyTextObject::draw(sf::RenderWindow* targetWindow)
{
	AGameObject::draw(targetWindow);

	if (this->text != nullptr)
		targetWindow->draw(*this->text);
}