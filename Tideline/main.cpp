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
	RenderWindow window(VideoMode({ 1080, 640 }), "Tideline");
	Clock clock;

	Texture player_sprite_sheet;

	if (!player_sprite_sheet.loadFromFile("assets/player_sprite_sheet.png"))
		return -1;

	Player player(player_sprite_sheet, 640, 300);
	player.setIdle();

	PhysicsObject box(300.f, 100.f, 26 * 2.f, 26 * 2.f);

	Vector2f control_speed(0.0f, 0.0f);
	std::vector<Tile> tiles;
	tiles.emplace_back(0.f, 640.f, 1080.f, 64.f);
	tiles.emplace_back(20.f, 640-64.f, 64.f, 64.f);

	while (window.isOpen()) {
		float delta_time = clock.restart().asSeconds();

		if (delta_time > 0.05f)
			delta_time = 0.05f;

		while (const std::optional event = window.pollEvent()) {
			if (event->is<Event::Closed>()) {
				window.close();
			}

			if (const auto* keyPressed = event->getIf<Event::KeyPressed>()) {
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
				else if (keyPressed->code == Keyboard::Key::Space) {
					if (player.grounded) {
						player.velocity.y = -800.f;
						player.grounded = false;
						player.setJump();
					}
				}
			}
		}

		if ((!Keyboard::isKeyPressed(Keyboard::Key::D) && !Keyboard::isKeyPressed(Keyboard::Key::A))) {
			control_speed.x = 0;
			if (!player.jump_animation_playing)
				player.setIdle();
		}

		player.velocity.x = control_speed.x;
		player.update(delta_time, tiles);
		player.animate(delta_time);

		box.update(delta_time, tiles);

		window.clear(Color::White);
		player.draw(window);
		window.draw(box.sprite);

		for (const auto& tile : tiles) {
			window.draw(tile.sprite);
		}

		window.display();
	}
}