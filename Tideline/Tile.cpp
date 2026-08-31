#include "Tile.h"

Tile::Tile(float x, float y, float w, float h) {
	collisionRect.position = Vector2f(x, y);
	collisionRect.size = Vector2f(w, h);
}

void Tile::update(float delta_time) {
	collisionRect.position = position;
}

void Tile::draw(RenderWindow& window) {
	window.draw(sprite);
}