#pragma once
#include <SFML/Graphics.hpp>
#include <ostream>
#include <istream>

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
		float h,
		int texture_id
	);

	void update(float delta_time);
	void draw(RenderWindow& window);
	void save(std::ostream& file) const;

	// Physics and collision variables
	Vector2f velocity;
	Vector2f position;
	Sprite sprite;
	FloatRect collisionRect;

	int texture_id;
};