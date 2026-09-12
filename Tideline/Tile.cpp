#include "Tile.h"

Tile::Tile(
	const Texture& texture,
	float x,
	float y,
	float w,
	float h
) : sprite(texture) {
	collisionRect.position = Vector2f(x, y);
	collisionRect.size = Vector2f(w, h);
	sprite.setPosition(collisionRect.position);
	sprite.setScale(Vector2f(2.f, 2.f));
}

void Tile::update(float delta_time) {
	sprite.setPosition(collisionRect.position);
	collisionRect.position = position;
}

void Tile::draw(RenderWindow& window) {
	window.draw(sprite);
}