#include "main.h"
#include "player.h"
#include "PhysicsObject.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <cmath>
#include <vector>

using namespace sf;

void handleKeyPressed( // We have to take in all the variables from the old code
	const sf::Event::KeyPressed& keyPressed,
	Player& player,
	Vector2f& control_speed, 
	bool& pick_up_key_buffer,
	PhysicsObject& box
) {

	// Movement keys D, A, Space, pick  up key E
	if (keyPressed.code == Keyboard::Key::D) { // we had to change keyPressed-> to keyPressed. because its no longer a pointer
		if (!player.jump_animation_playing)
			player.setWalk();
		control_speed.x = 300;
		player.flip = 1;
	}
	else if (keyPressed.code == Keyboard::Key::A) {
		if (!player.jump_animation_playing)
			player.setWalk();
		control_speed.x = -300;
		player.flip = -1;
	}
	else  if (keyPressed.code == Keyboard::Key::E) {
		if (pick_up_key_buffer && player.collision_box.findIntersection(box.collision_box)) {
			box.in_inventory = not box.in_inventory;
			pick_up_key_buffer = false;
		}
	}
	else if (keyPressed.code == Keyboard::Key::Space) {
		if (player.grounded) {
			player.velocity.y = -800.f;
			player.grounded = false;
			player.setJump();
		}
	}
}

void handleKeyReleased(
	const sf::Event::KeyReleased& keyReleased,
	bool& pick_up_key_buffer
) {
	if (keyReleased.code == sf::Keyboard::Key::E) {
		pick_up_key_buffer = true;
	}
}

void handleMousePressed(
	const sf::Event::MouseButtonPressed& mousePressed,
	const sf::Vector2f& grid_position,
	std::vector<Tile>& tiles,
	float tile_size
) {
	if (mousePressed.button != sf::Mouse::Button::Left)
		return;

	bool tile_already_exists = false;

	for (const auto& tile : tiles) {
		if (tile.sprite.getPosition() == grid_position) {
			tile_already_exists = true;
			break;
		}
	}

	bool inside_window =
		grid_position.x >= 0.f &&
		grid_position.y >= 0.f &&
		grid_position.x < 1080.f &&
		grid_position.y < 640.f;

	if (!tile_already_exists && inside_window) { // emplace_back() just adds a new tile to the tiles list.
		tiles.emplace_back(
			grid_position.x,
			grid_position.y,
			tile_size,
			tile_size
		);
	}
}

void handleEvents(
	sf::RenderWindow& window,
	Player& player,
	PhysicsObject& box,
	sf::Vector2f& control_speed,
	bool& pick_up_key_buffer,
	const sf::Vector2f& grid_position,
	std::vector<Tile>& tiles,
	float tile_size
) {
	while (const std::optional event = window.pollEvent()) {
		if (event->is<sf::Event::Closed>()) {
			window.close();
		}

		if (const auto* mousePressed =
			event->getIf<sf::Event::MouseButtonPressed>()) {

			handleMousePressed(*mousePressed, grid_position, tiles, tile_size);
		}

		if (const auto* keyPressed =
			event->getIf<sf::Event::KeyPressed>()) {

			handleKeyPressed(
				*keyPressed,
				player,
				control_speed,
				pick_up_key_buffer,
				box
			);
		}

		if (const auto* keyReleased =
			event->getIf<sf::Event::KeyReleased>()) {

			handleKeyReleased(*keyReleased, pick_up_key_buffer);
		}
	}
}

int main() {
	
	// Initialization of important runtime variables

	RenderWindow window(VideoMode({ 1080, 640 }), "Tideline");
	Clock clock;

	Texture player_sprite_sheet;
	Texture box_sprite;
	Texture grass_tile_sprite;

	bool pick_up_key_buffer = true;

	if (!player_sprite_sheet.loadFromFile("assets/player_sprite_sheet.png"))
		return -1;
	
	if (!box_sprite.loadFromFile("assets/package.png"))
		return -1;

	if (!box_sprite.loadFromFile("assets/grass.png"))
		return -1;

	Player player(player_sprite_sheet, 640, 300);
	player.setIdle();

	PhysicsObject box(box_sprite, 300.f, 100.f, 52.f, 40.f);

	Vector2f control_speed(0.0f, 0.0f);
	std::vector<Tile> tiles;
	tiles.emplace_back(0.f, 640.f, 1080.f, 64.f);

	float tile_size = 64.f;
	RectangleShape tile_preview({ 64.f, 64.f });
	tile_preview.setFillColor(Color(255, 0, 0, 70)); // transparent red
	tile_preview.setOutlineColor(Color(180, 0, 0, 150));
	tile_preview.setOutlineThickness(2.f);

	// Main runtime loop
	while (window.isOpen()) {
		float delta_time = clock.restart().asSeconds();

		if (delta_time > 0.05f)
			delta_time = 0.05f;

		Vector2f mouse_world =
			window.mapPixelToCoords(Mouse::getPosition(window));

		Vector2f grid_position(
			std::floor(mouse_world.x / tile_size) * tile_size,
			std::floor(mouse_world.y / tile_size) * tile_size
		);

		tile_preview.setPosition(grid_position);

		handleEvents(window, player, box, control_speed, pick_up_key_buffer, grid_position, tiles, tile_size);

		// Animation state change
		if ((!Keyboard::isKeyPressed(Keyboard::Key::D) && !Keyboard::isKeyPressed(Keyboard::Key::A))) {
			control_speed.x = 0;
			if (!player.jump_animation_playing)
				player.setIdle();
		}

		// Update and drawing
		player.velocity.x = control_speed.x;
		player.update(box, delta_time, tiles);
		player.animate(delta_time);

		box.update(delta_time, tiles);

		window.clear(Color::White);
		player.draw(window);
		box.draw(window);

		window.draw(tile_preview);

		for (const auto& tile : tiles) {
			window.draw(tile.sprite);
		}

		window.display();
	}
}