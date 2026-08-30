#pragma once

#include <SFML/Graphics.hpp>
using namespace sf;

class player
{
public :
	player(const Texture& sprite_sheet, float x, float y);

	void update(float delta_time);
	void move(float x, float y);
	void animate(float delta_time);
	void draw(RenderWindow& window);
	void setWalk();
	void setCrouch();
	void setJump();
	void setIdle();

	bool jump_animation_playing = false;

	int frames;
	float frame_index;
	float frame_speed;

	float flip = 1.0f;
	Vector2i frame_pos;
	Vector2i frame_size;

private:
	Sprite sprite;
	Vector2f position;
	Vector2f velocity;

	FloatRect collisionRect;
};
