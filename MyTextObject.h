#pragma once
#include "AGameObject.h"

class MyTextObject: public AGameObject
{
public:
	MyTextObject();
	~MyTextObject();
	void initialize() override;
	void processInput(sf::Event event) override;
	void update(sf::Time deltaTime) override;
	void draw(sf::RenderWindow* targetWindow) override;

	sf::Text* getText() { return this->text; }

private:
	sf::Text* text;

};

