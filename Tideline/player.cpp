#include "player.h"

player::player(const Texture& sprite_sheet, float x, float y): sprite(sprite_sheet) {
	position = Vector2f(x, y);
	velocity = Vector2f(0.f, 0.f);

	sprite.setTextureRect(IntRect(frame_pos, frame_size));

	sprite.setPosition(position);
	sprite.setScale(Vector2f(2.f, 2.f));
}

void player::update(float delta_time) {
	position += velocity * delta_time;

	sprite.setTextureRect(IntRect(frame_pos, frame_size));

	sprite.setOrigin({
		frame_size.x / 2.f,
		frame_size.y / 2.f
	});

	sprite.setScale(Vector2f(flip * 2.f, 2.f));
	sprite.setPosition(position);

	collisionRect.position.x = position.x;
	collisionRect.position.y = position.y;
}

void player::move(float x, float y) {
	velocity.x = x;
	velocity.y = y;
}

void player::animate(float delta_time) {
	if (frame_index > frames) {
		if (jump_animation_playing) {
			jump_animation_playing = false;
			if (velocity.x != 0) {
				setWalk();
			}
			else {
				setIdle();
			}
		}
		frame_index = 0;
	}

	frame_index += frame_speed * delta_time;
	frame_pos.x = static_cast<int>(frame_index) * frame_size.x;
}

void player::draw(RenderWindow& window) {
	window.draw(sprite);
}

void player::setWalk() {
	frames = 21;
	frame_speed = 30;
	frame_pos.y = 0;
	frame_size.x = 26;
	frame_size.y = 38;
	
}

void player::setJump() {
	jump_animation_playing = true;
	frames = 28;
	frame_speed = 23;
	frame_pos.y = 38;
	frame_size.x = 26;
	frame_size.y = 40;
}

void player::setCrouch() {
	frames = 22;
	frame_speed = 23;
	frame_pos.y = 78;
	frame_size.x = 26;
	frame_size.y = 34;
}

void player::setIdle() {
	frames = 1;
	frame_speed = 2;
	frame_pos.y = 112;
	frame_size.x = 26;
	frame_size.y = 38;
}