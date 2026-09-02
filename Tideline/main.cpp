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
	tiles.emplace_back(20.f, 640-64.f, 64.f, 64.f);

	// Main runtime loop
	while (window.isOpen()) {
		float delta_time = clock.restart().asSeconds();

		if (delta_time > 0.05f)
			delta_time = 0.05f;

		// Main event loop
		while (const std::optional event = window.pollEvent()) {
			if (event->is<Event::Closed>()) {
				window.close();
			}

			// Mouse button events
			if (const auto* mouseEvent = event->getIf<Event::MouseButtonPressed>())
			{
				if (mouseEvent->button == Mouse::Button::Left)
				{
					Vector2i mouse_pos = mouseEvent->position;

					if (box.sprite.getGlobalBounds().contains(Vector2f(mouse_pos)))
					{
						box.in_inventory = not box.in_inventory;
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
					if (pick_up_key_buffer && (player.collision_box.contains(box.position))) {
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

		for (const auto& tile : tiles) {
			window.draw(tile.sprite);
		}

		window.display();
	}
}