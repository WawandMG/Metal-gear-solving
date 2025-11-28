#pragma once
#include <SFML/Graphics.hpp>
#include "Entity.h"
#include "Humanoid.h"
#include "Enemy.h"

namespace Frontend {
	void Frontend();

	void render_fade(sf::RenderWindow& window);

	void render_main_menu(sf::RenderWindow& window);

	void Render(sf::RenderWindow &window, std::string Back = "Back.png");
	void Render_enemy_turn(sf::RenderWindow& window, Enemy unit);
	void Render_Stats(sf::RenderWindow& window, Humanoid& Hero, Enemy& unit);
	
	void Render_death(sf::RenderWindow& window, int i);

	void Render_codec(sf::RenderWindow& window, int Speaker_ind);
	void Render_speaker(sf::RenderWindow& window, int Speaker_ind);

	void Init_enemies(std::vector<std::vector<Enemy>> &encounters);
	void Init(sf::Font& font);
};

