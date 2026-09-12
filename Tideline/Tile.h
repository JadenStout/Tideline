#pragma once

#include <SFML/Graphics.hpp>
using namespace sf;

class Tile
{
public:
	Tile(
		const Texture&
		texture,
		float x,
		float y,
		float w,
		float h
	);

	void update(float delta_time);
	void draw(RenderWindow& window);

	Vector2f velocity;
	Vector2f position;
	Sprite sprite;
	FloatRect collisionRect;
};