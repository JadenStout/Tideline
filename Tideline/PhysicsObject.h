#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "tile.h"

using namespace sf;

class PhysicsObject
{
public:
	PhysicsObject(float x, float y, float w, float h);
	void update(float delta_time, const std::vector<Tile>& tiles);
	void updateCollisionBox();

	float inventory_offset_x;
	float inventory_offset_y;

	Vector2f velocity;
	RectangleShape sprite;
	Vector2f position;

	bool grounded = false;

	FloatRect collision_box;
	Vector2f collision_size = Vector2f(26 * 2.f, 26 * 2.f);

};

