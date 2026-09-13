#include "Button.h"

Button::Button(
	const Texture& texture,
	const Font& font,
	const String& label,
	const Vector2f& position,
	const Vector2f& size
) : text(font), sprite(texture) {

	// Initializing the sprite and text
	sprite.setScale(size);
	sprite.setPosition(position);

	text.setString(label);
	text.setCharacterSize(48);
	text.setFillColor(Color::White);

	sf::FloatRect textBounds = text.getLocalBounds(); // Gets the texts bounds (its not scaled)
	text.setOrigin({
		textBounds.position.x + textBounds.size.x / 2.f,
		textBounds.position.y + textBounds.size.y / 2.f
	});

	text.setPosition(sprite.getGlobalBounds().getCenter());
}

void Button::update(Vector2f mouse_position) {
	text.setPosition(sprite.getGlobalBounds().getCenter());
	return;
}

bool Button::isClicked(Vector2f mouse_position) const {
	return sprite.getGlobalBounds().contains(mouse_position); // The reason this works is because we are testing in the mousePressed event
}

void Button::draw(RenderWindow& window) const {
	window.draw(sprite);
	window.draw(text); // Drawing text over the button
}