#include "Player.h"

Player::Player(const Texture& sprite_sheet, float x, float y): sprite(sprite_sheet) {
	position = Vector2f(x, y);
	velocity = Vector2f(0.f, 0.f);

	sprite.setTextureRect(IntRect(frame_pos, frame_size));

	sprite.setPosition(position);
	sprite.setScale(Vector2f(2.f, 2.f));

	updateCollisionBox();
}

void Player::update(float delta_time, const std::vector<Tile>& tiles) {
	velocity.y += 2000.f * delta_time;

	// Move and resolve X
	position.x += velocity.x * delta_time;
	updateCollisionBox();

	for (const auto& tile : tiles) {
		if (auto overlap =
			collision_box.findIntersection(tile.collisionRect)) {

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

	// Move and resolve Y
	grounded = false;

	position.y += velocity.y * delta_time;
	updateCollisionBox();

	for (const auto& tile : tiles) {
		if (auto overlap =
			collision_box.findIntersection(tile.collisionRect)) {

			if (velocity.y > 0.f) {
				position.y -= overlap->size.y;
				velocity.y = 0.f;
				grounded = true;
			}
			else if (velocity.y < 0.f) {
				position.y += overlap->size.y;
				velocity.y = 0.f;
			}

			updateCollisionBox();
		}
	}

	// Update sprite after physics is finished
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
void Player::move(float x, float y) {
	position.x += x;
	position.y += y;
	sprite.setPosition(position);
}

void Player::animate(float delta_time) {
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

void Player::updateCollisionBox() {
	collision_box.position = {
		position.x - collision_size.x / 2.f,
		position.y - collision_size.y / 2.f
	};

	collision_box.size = collision_size;
}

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