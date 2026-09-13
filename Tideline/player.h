#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "tile.h"
#include "PhysicsObject.h"

using namespace sf;

class Player
{
public :
	Player(const Texture& sprite_sheet, float x, float y);

	void update(PhysicsObject& entity, float delta_time, const std::vector<Tile>& tiles);
	void move(float x, float y);
	void animate(float delta_time);
	void draw(RenderWindow& window);
	void updateBox(PhysicsObject& entity);
	void updateCollisionBox();
	void setWalk();
	void setCrouch();
	void setJump();
	void setIdle();

	// Animation Variables
	bool jump_animation_playing = false;

	int frames;
	float frame_index;
	float frame_speed;

	float flip = 1.0f;
	Vector2i frame_pos;
	Vector2i frame_size;

	// Physics Variables
	Vector2f velocity;
	Sprite sprite;
	Vector2f position;

	// Collision Variables
	bool grounded = false;

	FloatRect collision_box;
	Vector2f collision_size = Vector2f(26*2.f, 38*2.f);

	// Inventory Variables
	int pick_up_range;

};
