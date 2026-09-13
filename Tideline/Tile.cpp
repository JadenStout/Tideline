#include "Tile.h"

Tile::Tile(
	const Texture& texture,
	float x,
	float y,
	float w,
	float h,
	int texture_id
) : sprite(texture), texture_id(texture_id) {
	collisionRect.position = Vector2f(x, y);
	collisionRect.size = Vector2f(w, h);
	sprite.setPosition(collisionRect.position);
	sprite.setScale(Vector2f(2.f, 2.f));
}

void Tile::update(float delta_time) { // Updates the tiles collision rect
	sprite.setPosition(collisionRect.position);
	collisionRect.position = position;
}

void Tile::draw(RenderWindow& window) {
	window.draw(sprite);
}

void Tile::save(std::ostream& file) const { // Opens a file and saves all the data from the Tile to the File
	file << texture_id << ' '
		<< collisionRect.position.x << ' '
		<< collisionRect.position.y << ' '
		<< collisionRect.size.x << ' '
		<< collisionRect.size.y << '\n';
}