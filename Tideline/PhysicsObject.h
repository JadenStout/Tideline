#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "tile.h"

using namespace sf;

class PhysicsObject
{
public:
	PhysicsObject(const Texture& sprite_sheet, float x, float y, float w, float h);
	void update(float delta_time, const std::vector<Tile>& tiles);
	void updateCollisionBox();
	void draw(RenderWindow& window);

	// Inventory variables
	bool in_inventory;
	float inventory_offset_x;
	float inventory_offset_y;

	// Physics related variables
	Vector2f velocity;
	Sprite sprite;
	Vector2f position;

	// Collision variables
	bool grounded = false;

	FloatRect collision_box;
	Vector2f collision_size = Vector2f(26 * 2.f, 26 * 2.f);

};

