#include "Player.h"
#include <iostream>

Player::Player(
	const Texture& sprite_sheet,
	float x,
	float y
): sprite(sprite_sheet) {
	// Initialized variables for the player
	position = Vector2f(x, y);
	velocity = Vector2f(0.f, 0.f);

	sprite.setTextureRect(IntRect(frame_pos, frame_size));

	sprite.setPosition(position);
	sprite.setScale(Vector2f(2.f, 2.f));

	updateCollisionBox();

	pick_up_range = 20;
}

void Player::update(
	PhysicsObject& entity
	,float delta_time,
	const std::vector<Tile>& tiles
) {
	// Gravity is Universally 2000.f * delta_time
	updateBox(entity);
	velocity.y += 2000.f * delta_time;

	position.x += velocity.x * delta_time;
	updateCollisionBox();

	// Horizontal Collision
	for (const auto& tile : tiles) {
		// Testing overlaps
		if (auto overlap =
			collision_box.findIntersection(tile.collisionRect)) {
			// Setting velocity based off direction
			if (velocity.x > 0.f) {
				position.x -= overlap->size.x;
			}
			else if (velocity.x < 0.f) {
				position.x += overlap->size.x;
			}

			velocity.x = 0.f;
			updateCollisionBox();
		}
	}

	grounded = false;

	position.y += velocity.y * delta_time;
	updateCollisionBox();

	// Vertical COllision
	for (const auto& tile : tiles) {
		// Same overlap as before
		if (auto overlap =
			collision_box.findIntersection(tile.collisionRect)) {

			// Setting velocity based off vertical direction
			if (velocity.y > 0.f) {
				position.y -= overlap->size.y;
				velocity.y = 0.f;
				jump_animation_playing = false;
				grounded = true;
			}
			else if (velocity.y < 0.f) {
				position.y += overlap->size.y;
				velocity.y = 0.f;
			}

			updateCollisionBox();
		}
	}

	// sets the viewing area on the player_sprite_sheet
	sprite.setTextureRect(IntRect(frame_pos, frame_size));

	sprite.setOrigin({
		frame_size.x / 2.f,
		frame_size.y / 2.f
		});

	sprite.setScale({
		flip * 2.f,
		2.f
		});

	sprite.setPosition(position);
}
void Player::move(
	float x,
	float y
) {
	// Moves the player
	position.x += x;
	position.y += y;
	sprite.setPosition(position);
}

void Player::animate(float delta_time) {
	// updates animation states based off frame index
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

    // Caclulates the current frame
	frame_index += frame_speed * delta_time;

	// Casts the frames number on the horizontal axis to an integer
	frame_pos.x = static_cast<int>(frame_index) * frame_size.x;
}

void Player::updateCollisionBox() {
	// Sets the players collision box to infront of the texture
	collision_box.position = {
		position.x - collision_size.x / 2.f,
		position.y - collision_size.y / 2.f
	};

	collision_box.size = collision_size;
}

void Player::updateBox(PhysicsObject& entity) {
	// updates the boxes position based off of variables in the PhysicsObejct class
	if (!entity.in_inventory)
		return;

	entity.position.y = position.y + entity.inventory_offset_y;

	if (flip < 0) {
		entity.position.x = position.x + entity.inventory_offset_x - entity.collision_size.x;
	}
	else {
		entity.position.x = position.x + entity.inventory_offset_x;
	}
}

// The rest of the functions are based off of initialized variables
void Player::draw(RenderWindow& window) {
	window.draw(sprite);
}

void Player::setWalk() {
	frames = 21;
	frame_speed = 30;
	frame_pos.y = 0;
	frame_size.x = 26;
	frame_size.y = 38;
	
}

void Player::setJump() {
	jump_animation_playing = true;
	frames = 28;
	frame_speed = 23;
	frame_pos.y = 38;
	frame_size.x = 26;
	frame_size.y = 40;
}

void Player::setCrouch() {
	frames = 22;
	frame_speed = 23;
	frame_pos.y = 78;
	frame_size.x = 26;
	frame_size.y = 34;
}

void Player::setIdle() {
	frames = 1;
	frame_speed = 2;
	frame_pos.y = 112;
	frame_size.x = 26;
	frame_size.y = 38;
}