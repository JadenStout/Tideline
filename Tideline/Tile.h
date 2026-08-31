#pragma once

#include <SFML/Graphics.hpp>
using namespace sf;

class Tile
{
public:
	Tile(float x, float y, float w, float h);

	void update(float delta_time);
	void draw(RenderWindow& window);

	Vector2f velocity;
	Vector2f position;
	RectangleShape sprite;
	FloatRect collisionRect;
};