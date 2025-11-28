#include "Humanoid.h"

Humanoid::Humanoid() {
	cur = 0;

	Max_mana_val = 100;
	set_hp(100);
	set_Max_hp(100);
	set_mana(0);
	Sprites.resize(1);
	Textures.resize(1);
	// 240 на 400
	coords = {150, 500}; // 1 - from the lft, 2 - from the up
	if (true) {
		//Textures[0].setSrgb(true);
		//Textures[0].setRepeated(true);
		Textures[0].loadFromFile("Texturka.png");
	}
	if (true) {
		Sprites[0].setTexture(Textures[0]);
		Sprites[0].setTextureRect(sf::IntRect(0, 0, 240, 420)); // rectleft recttop rectwidth recthight
		Sprites[0].setPosition(sf::Vector2f(coords.first, coords.second));
	}

}

bool Humanoid::IsEnemy() {
	return false;
}

void Humanoid::render(sf::RenderWindow& window) {
	window.draw(Sprites[cur]);    
}
