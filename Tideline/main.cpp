#include "main.h"
#include "player.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <cmath>

using namespace sf;

int main() {
	RenderWindow window(VideoMode({ 1080, 640 }), "Tideline");
	Clock clock;

	Texture player_sprite_sheet;

	if (!player_sprite_sheet.loadFromFile("assets/player_sprite_sheet.png"))
		return -1;

	player player0(player_sprite_sheet, 640, 300);
	player0.setIdle();

	Vector2f control_speed(0.0f, 0.0f);

	while (window.isOpen()) {
		float delta_time = clock.restart().asSeconds();

		if (delta_time > 0.05f)
			delta_time = 0.05f;

		player0.move(control_speed.x, control_speed.y);
		player0.update(delta_time);
		player0.animate(delta_time);

		while (const std::optional event = window.pollEvent()) {
			if (event->is<Event::Closed>()) {
				window.close();
			}

			if (const auto* keyPressed = event->getIf<Event::KeyPressed>()) {
				if (keyPressed->code == Keyboard::Key::D) {
					if (!player0.jump_animation_playing)
						player0.setWalk();
					control_speed.x = 200;
					player0.flip = 1;
				}
				else if (keyPressed->code == Keyboard::Key::A) {
					if (!player0.jump_animation_playing)
						player0.setWalk();
					control_speed.x = -200;
					player0.flip = -1;
				}
				else if (keyPressed->code == Keyboard::Key::Space) {
					player0.setJump();
				}
			}
		}

		if ((!Keyboard::isKeyPressed(Keyboard::Key::D) && !Keyboard::isKeyPressed(Keyboard::Key::A))) {
			control_speed.x = 0;
			if (!player0.jump_animation_playing)
				player0.setIdle();
		}

		window.clear(Color::White);
		player0.draw(window);
		window.display();
	}
}