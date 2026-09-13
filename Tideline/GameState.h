#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

class GameState
{
public:
	virtual ~GameState() = default;

	virtual void handleEvent(const Event& event) = 0;
	virtual void update(float delta_time) = 0;
	virtual void draw(RenderWindow& window) = 0;
};

