#pragma once
#include "Humanoid.h"

class Enemy : public Entity {
public:
	Enemy();
	Enemy(sf::Texture file, int oper, int health);
	Enemy(sf::Texture file, std::string deth, int oper, int health);
	int cur;
	int time_for_answer;
	std::pair<int, int> coords;

	int Time_passed();
	bool IsEnemy() override;
	std::string Generate_question();
	bool Check_answer(std::string ans);
	void render(sf::RenderWindow& window) override;
	double TimeLeft_to_TotalTime();
	std::string Death;
protected:
	std::vector<sf::Texture*> Textures;
	std::vector<sf::Sprite> Sprites;
private:
	int Solution;
	int Operation;
	clock_t st;
};

