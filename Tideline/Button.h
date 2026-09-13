#pragma once
#include <SFML/Graphics.hpp>
#include <string>

using namespace sf;

class Button // Just the button class the Ui is the wrapper for this class
{
public:
	Button(const Texture& texture, const Font& font, const String& label, const Vector2f& position, const Vector2f& size);

	void update(Vector2f mouse_position);
	bool isClicked(Vector2f mouse_position) const;
	void draw(RenderWindow& window) const;
	Sprite sprite;

private:
	Text text; // We dont let other things access the text of the button its not neccesary
};

