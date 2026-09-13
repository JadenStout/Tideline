#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Button.h"

using namespace sf;

class Ui
{
public:
	Ui(std::vector<Texture>& textures);

	void update(Vector2f mouse_position, int current_state_index);
	void draw(RenderWindow& window, int current_state_index);

	Button& getButton(int index); // Allows public access to public button variables
	bool tile_selection_screen = false;

private:
	Font mainFont;
	std::vector<Button> buttons; // Private button list no public access required
};