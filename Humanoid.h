#pragma once
#include "Entity.h"
enum BodyParts {
	Head = 0,
	Equipment,
	Arm_left,
	Body,
	Arm_right,
	Leg_left,
	Leg_right
	// etc
};

class Humanoid : public Entity {
public:
	Humanoid();
	void set_mana(int n) { mana_ = std::min(n, mana_); };
	int get_mana() { return mana_; }
	bool IsEnemy() override;
	void render(sf::RenderWindow& window) override;
	std::pair<int, int> coords;
	int cur;
protected:
	std::vector<sf::Texture> Textures;
	std::vector<sf::Sprite> Sprites;
private:
	int mana_;
	int Max_mana_val;
	
};


