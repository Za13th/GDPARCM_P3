#pragma once
#include "AGameObject.h"
#include <SFML/Graphics.hpp>

class MyProgressBar : public AGameObject {
public:

    MyProgressBar();
    void initialize() override;
    void processInput(sf::Event event) override;
    void update(sf::Time deltaTime) override;
    void draw(sf::RenderWindow* targetWindow) override;

    void incrementProgress();
    float getProgress() const;

private:
    float progress = 0.0f; 

    sf::RectangleShape* fullBar; 
    sf::RectangleShape* progressBar; 
    sf::Text* text;
};
