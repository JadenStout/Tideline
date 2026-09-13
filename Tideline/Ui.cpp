#include "Ui.h"
#include <iostream>

Ui::Ui(std::vector<Texture>& textures) {
	if (!mainFont.openFromFile("assets/font.ttf")) {
		std::cout << "Could not open the requested font!";
	}

	// Emplace buttons here
	buttons.emplace_back(
		textures[5],
		mainFont,
		"Play",
		Vector2f(0.f, 0.f),
		Vector2f(8.f, 8.f)
	);

	// Please look at the un-holy obelisk of repeated code (I will fix this dont worry)
	buttons.emplace_back(textures[2], mainFont, "", Vector2f(0.f * 64.f, 0.f), Vector2f(2.f, 2.f));
	buttons.emplace_back(textures[3], mainFont, "", Vector2f(1.f * 64.f, 0.f), Vector2f(2.f, 2.f));
	buttons.emplace_back(textures[4], mainFont, "", Vector2f(2.f * 64.f, 0.f), Vector2f(2.f, 2.f));
	buttons.emplace_back(textures[6], mainFont, "", Vector2f(3.f * 64.f, 0.f), Vector2f(2.f, 2.f));
	buttons.emplace_back(textures[7], mainFont, "", Vector2f(4.f * 64.f, 0.f), Vector2f(2.f, 2.f));
	buttons.emplace_back(textures[8], mainFont, "", Vector2f(5.f * 64.f, 0.f), Vector2f(2.f, 2.f));
	buttons.emplace_back(textures[9], mainFont, "", Vector2f(6.f * 64.f, 0.f), Vector2f(2.f, 2.f));
	buttons.emplace_back(textures[10], mainFont, "", Vector2f(7.f * 64.f, 0.f), Vector2f(2.f, 2.f));
	buttons.emplace_back(textures[11], mainFont, "", Vector2f(8.f * 64.f, 0.f), Vector2f(2.f, 2.f));
}

void Ui::update(Vector2f mouse_position, int current_state_index) {
	if (current_state_index == 0) { // Only update the first button on splash screen
		buttons[0].update(mouse_position);
	}
	else {
		for (std::size_t i = 1; i < buttons.size(); i++) { // We start at 1 because we want to skip the first button
			buttons[i].update(mouse_position);
		}
	}
}

void Ui::draw(RenderWindow& window, int current_state_index) {

	if (current_state_index == 0) {
		Vector2f sprite_size = Vector2f(buttons[0].sprite.getGlobalBounds().size.x, buttons[0].sprite.getGlobalBounds().size.y); // Gets the sprites size and seperates it
		buttons[0].sprite.setPosition(Vector2f(window.getSize().x / 2.f - sprite_size.x / 2.f, window.getSize().y / 2.f - sprite_size.y / 2.f)); // Uses that to re alighn the button
		buttons[0].draw(window);
	}
	else {
		if (!tile_selection_screen)
			return;
		for (std::size_t i = 1; i < buttons.size(); i++) {
			buttons[i].draw(window);
		}
	}
}

Button& Ui::getButton(int index) {
	return buttons[index];
}