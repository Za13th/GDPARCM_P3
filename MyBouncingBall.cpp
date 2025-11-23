#include "MyBouncingBall.h"
#include "BaseRunner.h"

MyBouncingBall::MyBouncingBall() : AGameObject("BouncingBall")
{
	ball = new sf::CircleShape(radius);
	ball->setFillColor(sf::Color::Red); 
	ball->setOrigin(radius, radius);

	velocity = sf::Vector2f(0.0f, 50.0f); // Initial velocity
}

void MyBouncingBall::initialize()
{
	ball->setPosition(BaseRunner::WINDOW_WIDTH / 2, BaseRunner::WINDOW_HEIGHT / 2);
}

void MyBouncingBall::processInput(sf::Event event)
{
	static bool pressed = false;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::R) && !pressed)
	{
		ball->setPosition(BaseRunner::WINDOW_WIDTH / 2, BaseRunner::WINDOW_HEIGHT / 2);
		velocity = sf::Vector2f(0.0f, 50.0f);
		pressed = true;
	}
	else

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) && !pressed)
	{
		velocity.y -= 100.0f;
		//pressed = true;
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) && !pressed)
	{
		velocity.y += 100.0f;
		//pressed = true;
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) && !pressed)
	{
		velocity.x -= 100.0f;
		//pressed = true;
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) && !pressed)
	{
		velocity.x += 100.0f;
		//pressed = true;
	}
	else 
		pressed = false;
	
}

void MyBouncingBall::update(sf::Time deltaTime)
{
	sf::Vector2f position = ball->getPosition();
	position += velocity * deltaTime.asSeconds();

	if (position.x - radius < 0)
	{
		position.x = radius;             
		velocity.x = -velocity.x;

		if (velocity.x > 1) velocity.x -= 50.0f;
		else if (velocity.x < -1) velocity.x += 50.0f;
	}
	else if (position.x + radius > BaseRunner::WINDOW_WIDTH)
	{
		position.x = BaseRunner::WINDOW_WIDTH - radius;   
		velocity.x = -velocity.x;

		if (velocity.x > 1) velocity.x -= 50.0f;
		else if (velocity.x < -1) velocity.x += 50.0f;
	}


	if (position.y - radius < 0)
	{
		position.y = radius;              
		velocity.y = -velocity.y;

		if (velocity.y > 1) velocity.y -= 50.0f;
		else if (velocity.y < -1) velocity.y += 50.0f;
	}
	else if (position.y + radius > BaseRunner::WINDOW_HEIGHT)
	{
		position.y = BaseRunner::WINDOW_HEIGHT - radius; 
		velocity.y = -velocity.y;

		if (velocity.y > 1) velocity.y -= 50.0f;
		else if (velocity.y < -1) velocity.y += 50.0f;
	}


	ball->setPosition(position);
}

void MyBouncingBall::draw(sf::RenderWindow* targetWindow)
{
	AGameObject::draw(targetWindow);
	if (ball != nullptr)
		targetWindow->draw(*ball);
}
