#include "main.h"
#include "player.h"
#include "PhysicsObject.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <cmath>
#include <vector>

using namespace sf;

int main() {
	
	// Initialization of important runtime variables

	RenderWindow window(VideoMode({ 1080, 640 }), "Tideline");
	Clock clock;

	Texture player_sprite_sheet;
	Texture box_sprite;

	bool pick_up_key_buffer = true;

	if (!player_sprite_sheet.loadFromFile("assets/player_sprite_sheet.png"))
		return -1;
	
	if (!box_sprite.loadFromFile("assets/package.png"))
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

		// Main event loop
		while (const std::optional event = window.pollEvent()) {
			if (event->is<Event::Closed>()) {
				window.close();
			}

			if (const auto* mousePressed = event->getIf<Event::MouseButtonPressed>()) {
				if (mousePressed->button == Mouse::Button::Left) {
					bool tile_already_exists = false;

					for (const auto& tile : tiles) {
						if (tile.sprite.getPosition() == grid_position) {
							tile_already_exists = true;
							break;
						}
					}

					// Keeps placement inside the game window and prevents duplicates
					if (!tile_already_exists &&
						grid_position.x >= 0.f &&
						grid_position.y >= 0.f &&
						grid_position.x < 1080.f &&
						grid_position.y < 640.f) {

						tiles.emplace_back(
							grid_position.x,
							grid_position.y,
							tile_size,
							tile_size
						);
					}
				}
			}

			// KeyPressed events
			if (const auto* keyPressed = event->getIf<Event::KeyPressed>()) {
				// Movement keys D, A, Space, pick  up key E
				if (keyPressed->code == Keyboard::Key::D) {
					if (!player.jump_animation_playing)
						player.setWalk();
					control_speed.x = 300;
					player.flip = 1;
				}
				else if (keyPressed->code == Keyboard::Key::A) {
					if (!player.jump_animation_playing)
						player.setWalk();
					control_speed.x = -300;
					player.flip = -1;
				}
				else  if (keyPressed->code == Keyboard::Key::E) {
					if (pick_up_key_buffer && player.collision_box.findIntersection(box.collision_box)) {
						box.in_inventory = not box.in_inventory;
						pick_up_key_buffer = false;
					}
				}
				else if (keyPressed->code == Keyboard::Key::Space) {
					if (player.grounded) {
						player.velocity.y = -800.f;
						player.grounded = false;
						player.setJump();
					}
				}
			}

			// KeyReleased events
			if (const auto* keyReleased = event->getIf<Event::KeyReleased>()) {
				if (keyReleased->code == Keyboard::Key::E) {
					pick_up_key_buffer = true;
				}
			}
		}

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