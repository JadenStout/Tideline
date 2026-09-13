#include "main.h"
#include "player.h"
#include "PhysicsObject.h"
#include "Ui.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>

using namespace sf;

void loadTextures(
	std::vector<Texture>& textures,
	std::vector<String>& filenames
) {
	for (int i = 0; i < textures.size(); i++) { // Just looping through the texture size and getting filenames
		String full_path = "assets/" + filenames[i] + ".png";

		if (!textures[i].loadFromFile(full_path.toAnsiString())) { // I have no clue what toAnsiString is but it converts strings to system paths
			std::cout << "Some texture loading error occured!";
		}
	}
}

void newTile(std::vector<Tile>& tiles, Vector2f grid_position, Texture& texture, float tile_size, int texture_id) {
	bool tile_already_exists = false;

	for (const auto& tile : tiles) { // This allows us to loop through all the tiles
		if (tile.sprite.getPosition() == grid_position) {
			tile_already_exists = true;
			break;
		}
	}

	bool inside_window = true;

	if (!tile_already_exists && inside_window) { // Emplace_back() just adds a new tile to the tiles list.
		tiles.emplace_back(
			texture,
			grid_position.x,
			grid_position.y,
			tile_size,
			tile_size,
			texture_id
		);
	}
}

void deleteTile(std::vector<Tile>& tiles, Vector2f mouse_position) {
	for (auto tile = tiles.begin(); tile != tiles.end(); ++tile) {
		if (tile->sprite.getGlobalBounds().contains(mouse_position)) { // Kind of self explanatory we just find the tile under the mouse and delete it
			tiles.erase(tile);
			return;
		}
	}
}

void saveLevel(std::vector<Tile>& tiles, String filename) {
	std::ofstream file(filename.toAnsiString());

	if (!file.is_open())
		return;

	file << tiles.size() << '\n'; // Adds the tile count to the list first

	for (const Tile& tile : tiles) { // Saves all the tiles
		tile.save(file);
	}
}

std::vector<Tile> loadLevel(const std::vector<Texture>& textures, String filename) {
	std::vector<Tile> tiles;
	std::ifstream file(filename.toAnsiString());

	int tile_count; // Gets tile count
	file >> tile_count;

	for (int i = 0; i < tile_count; i++) { // Uses tile count to loop through lines of the file
		int texture_id;
		float x, y, w, h;

		file >> texture_id >> x >> y >> w >> h;

		Tile tile(textures[texture_id], x, y, w, h, texture_id);

		tiles.push_back(tile);
	}

	return tiles;
}

int main() {
	
	// Initialization of important runtime variables

	// Window and runtime variables
	RenderWindow window(VideoMode({ 640, 896 }), "Tideline");
	Clock clock;

	View camera = window.getDefaultView();

	// Texture variables
	std::vector<Texture> textures(12);
	std::vector<String> filenames = {
		"player_sprite_sheet",
		"box_sprite",
		"grass_tile_sprite",
		"dirt_tile_sprite",
		"dirt_back_tile_sprite",
		"sign_sprite",
		"grass_back_TL",
		"grass_back_T",
		"grass_back_TR",
		"grass_back_L",
		"grass_back_M",
		"grass_back_R"
	};

	loadTextures(textures, filenames);
	Ui ui(textures);
	int tile_texture_index = 2;

	// Player variables
	Player player(textures[0], 640, 300);
	PhysicsObject box(textures[1], 300.f, 100.f, 52.f, 40.f);
	player.setIdle();

	// Nuanced variables
	Vector2f control_speed(0.0f, 0.0f);
	bool pick_up_key_buffer = true;

	// Tile variables
	std::vector<Tile> tiles;

	//for (int i = 0; i <= 20; i++) {
	//	tiles.emplace_back(
	//		textures[2],
	//		i * 64.f,
	//		640.f,
	//		64.f,
	//		64.f,
	//		2
	//	);
	//}

	float tile_size = 64.f;
	RectangleShape tile_preview({ 64.f, 64.f });
	tile_preview.setFillColor(Color(255, 0, 0, 70)); // Transparent red
	tile_preview.setOutlineColor(Color(180, 0, 0, 150));
	tile_preview.setOutlineThickness(2.f);

	// State management variables
	int current_state_index = 0;
	int current_layer = 0;

	// Main runtime loop
	while (window.isOpen()) {
		float delta_time = clock.restart().asSeconds();

		if (delta_time > 0.05f)
			delta_time = 0.05f;

		FloatRect player_bounds = player.sprite.getGlobalBounds();

		sf::Vector2f targetCenter = {
			player_bounds.position.x + player_bounds.size.x / 2.f,
			player_bounds.position.y + player_bounds.size.y / 2.f
		};

		sf::Vector2f currentCenter = camera.getCenter();

		float cameraSpeed = 5.f; // Smaller = more lag, larger = snappier
		float amount = std::min(cameraSpeed * delta_time, 1.f);

		camera.setCenter(currentCenter + (targetCenter - currentCenter) * amount);

		Vector2f mouse_position = Vector2f(Mouse::getPosition(window).x, Mouse::getPosition(window).y);

		if (current_state_index == 1)
			window.setView(camera);

		Vector2f mouse_world = window.mapPixelToCoords(Mouse::getPosition(window)); // Sets mouse position to world view 

		Vector2f grid_position(
			std::floor(mouse_world.x / tile_size) * tile_size,
			std::floor(mouse_world.y / tile_size) * tile_size
		);

		tile_preview.setPosition(grid_position);

		while (const std::optional event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) {
				window.close();
			}

			if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) { // ------------------------------------------------------------- Mouse Pressed

				if (mousePressed->button == sf::Mouse::Button::Left) {
					// This is where most of the buttons click events will be :D
					if (current_state_index == 0) {
						if (ui.getButton(0).isClicked(mouse_position)) {
							current_state_index = 1;
						}
					} else if (current_state_index == 1) {
						if (!ui.tile_selection_screen)
							break;
						if (ui.getButton(1).isClicked(mouse_position)) {
							tile_texture_index = 2;
							std::cout << "\nbutton 1 pressed";
						} else if (ui.getButton(2).isClicked(mouse_position)) {
							tile_texture_index = 3;
							std::cout << "\nbutton 2 pressed";
						} else if (ui.getButton(3).isClicked(mouse_position)) {
							tile_texture_index = 4;
							std::cout << "\nbutton 3 pressed";
						} else if (ui.getButton(4).isClicked(mouse_position)) {
							tile_texture_index = 6;
							std::cout << "\nbutton 4 pressed";
						} else if (ui.getButton(5).isClicked(mouse_position)) {
							tile_texture_index = 7;
							std::cout << "\nbutton 5 pressed";
						} else if (ui.getButton(6).isClicked(mouse_position)) {
							tile_texture_index = 8;
							std::cout << "\nbutton 6 pressed";
						} else if (ui.getButton(7).isClicked(mouse_position)) {
							tile_texture_index = 9;
							std::cout << "\nbutton 7 pressed";
						} else if (ui.getButton(8).isClicked(mouse_position)) {
							tile_texture_index = 10;
							std::cout << "\nbutton 8 pressed";
						} else if (ui.getButton(9).isClicked(mouse_position)) {
							tile_texture_index = 11;
							std::cout << "\nbutton 9 pressed";
						} else {
							newTile(tiles, grid_position, textures[tile_texture_index], tile_size, tile_texture_index); // Replace 2 with an index of what tile we want
						}
					}
				}

				if (mousePressed->button == sf::Mouse::Button::Right) {
					if (!ui.tile_selection_screen)
						break;
					deleteTile(tiles, mouse_world);
				}
			}

			if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) { // ----------------------------------------------------------------------- Key Pressed

				if (keyPressed->code == Keyboard::Key::G) {
					ui.tile_selection_screen = not ui.tile_selection_screen;
				}

				if (keyPressed->code == Keyboard::Key::K) {
					saveLevel(tiles, "level0.txt");
				}

				if (keyPressed->code == Keyboard::Key::L) {
					tiles = loadLevel(textures, "level0.txt");
				}

				// Movement keys D, A, Space, pick  up key E
				if (keyPressed->code == Keyboard::Key::D) { // We had to change keyPressed-> to keyPressed. because its no longer a pointer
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

			if (const auto* keyReleased = event->getIf<sf::Event::KeyReleased>()) { // --------------------------------------------------------------------- Key Released

				if (keyReleased->code == sf::Keyboard::Key::E) {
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

		window.clear(Color(152, 202, 212));

		// Update and drawing
		if (current_state_index == 0) { // State 0 or the splash screen
			ui.update(mouse_world, current_state_index);
			ui.draw(window, current_state_index);
		} else if (current_state_index == 1) { // State 1 the game state
			player.velocity.x = control_speed.x;
			player.update(box, delta_time, tiles);
			player.animate(delta_time);
			box.update(delta_time, tiles);
			ui.update(mouse_world, current_state_index);
	
			player.draw(window);
			box.draw(window);
			window.setView(window.getDefaultView());
			ui.draw(window, current_state_index);
			window.setView(camera);

			if (ui.tile_selection_screen)
				window.draw(tile_preview);

			for (const auto& tile : tiles) {
				window.draw(tile.sprite);
			}
		}

		window.display();
		
	}
}