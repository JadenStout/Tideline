#include "PhysicsObject.h"

PhysicsObject::PhysicsObject(const Texture& texture, float x, float y, float w, float h): in_inventory(false), position(x, y), velocity(0.f, 0.f), grounded(false), collision_size(w, h), sprite(texture) {
	sprite.setPosition(position);
	updateCollisionBox();

	inventory_offset_x = 0;
	inventory_offset_y = -10;
}

void PhysicsObject::update(float delta_time, const std::vector<Tile>& tiles) {
	if (!in_inventory)
		velocity.y += 2000.f * delta_time;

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

	sprite.setPosition(position);
}

void PhysicsObject::updateCollisionBox() {
	collision_box.position = {
		position.x,
		position.y
	};

	collision_box.size = collision_size;
}

void PhysicsObject::draw(RenderWindow& window) {
	window.draw(sprite);
}
