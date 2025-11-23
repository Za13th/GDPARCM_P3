#pragma once
#include "AGameObject.h"
class MyBouncingBall : public AGameObject
{
public:
	MyBouncingBall();
	void initialize() override;
	void processInput(sf::Event event) override;
	void update(sf::Time deltaTime) override;
	void draw(sf::RenderWindow* targetWindow) override;

private:
	sf::CircleShape* ball = nullptr;
	sf::Vector2f velocity;
	float radius = 50;
};

