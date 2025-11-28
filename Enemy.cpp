#include "Enemy.h"


Enemy::Enemy() {
	time_for_answer = 10;
	int a;
	a = rand() % 4;
	Operation = a;
	//if (a == 0) {
	//	Operation = "Sum";
	//}
	//else if (a == 1) {
	//	Operation = "Subtr";
	//} 
	// else if (a == 2) {
	//	Operation = "Del";
	//}
	//else {
	//	Operation = "Mult";
	//}

	cur = 0;
	set_damage(10);
	set_hp(30);
	set_Max_hp(30);
	Sprites.resize(1);
	Textures.resize(1);
	// 240 на 400
	coords = { 1200, 500 }; // 1 - from the lft, 2 - from the up
	if (true) {
		Textures[0]->setSrgb(true);
		//Textures[0]->setRepeated(true);
		Textures[0]->loadFromFile("Texturka_enemy_0.png");
	}
	if (true) {
		Sprites[0].setTexture(*Textures[0]);
		Sprites[0].setTextureRect(sf::IntRect(0, 0, 600, 600)); // rectleft recttop rectwidth recthight
		Sprites[0].setPosition(sf::Vector2f(coords.first, coords.second));
	}

}


Enemy::Enemy(sf::Texture file, int oper = -1, int health = 100) {
	Death = "Enemy_death.mp3";
	health = 1;
	time_for_answer = 10;
	int a;
	a = rand() % 4;
	Operation = a;
	if (oper != -1) {
		Operation = oper;
	}
	cur = 0;
	set_hp(health);
	set_Max_hp(health);
	set_damage(10);
	Sprites.resize(1);
	Textures.resize(1);
	// 240 на 400
	sf::Vector2u SZ = file.getSize();
	coords = { 1500 - SZ.x, 900 - SZ.y}; // 1 - from the lft, 2 - from the up
	if (true) {
		Textures[0] = new sf::Texture(file);
		//Textures[0]->setSrgb(true);
		//Textures[0]->setRepeated(true);
	}
	if (true) {
		Sprites[0].setTexture(*Textures[0]);
		Sprites[0].setTextureRect(sf::IntRect(0, 0, SZ.x, SZ.y)); // rectleft recttop rectwidth recthight
		Sprites[0].setPosition(sf::Vector2f(coords.first, coords.second));
	}

}
Enemy::Enemy(sf::Texture file, std::string deth, int oper = -1, int health = 100) {
	Death = deth;
	time_for_answer = 10;
	int a;
	a = rand() % 4;
	Operation = a;
	if (oper != -1) {
		Operation = oper;
	}
	cur = 0;
	set_hp(health);
	set_Max_hp(health);
	set_damage(10);
	Sprites.resize(1);
	Textures.resize(1);
	// 240 на 400
	sf::Vector2u SZ = file.getSize();
	coords = { 1500 - SZ.x, 900 - SZ.y }; // 1 - from the lft, 2 - from the up
	if (true) {
		Textures[0] = new sf::Texture(file);
		//Textures[0]->setSrgb(true);
		//Textures[0]->setRepeated(true);
	}
	if (true) {
		Sprites[0].setTexture(*Textures[0]);
		Sprites[0].setTextureRect(sf::IntRect(0, 0, SZ.x, SZ.y)); // rectleft recttop rectwidth recthight
		Sprites[0].setPosition(sf::Vector2f(coords.first, coords.second));
	}

}


std::string Enemy::Generate_question() {
	std::string Question = "";
	int x, y;
	switch (Operation) {
		case 0:
			x = rand() % 50 + 20;
			y = rand() % 20 + 13;
			Solution = x + y;
			Question += std::to_string(x) + " + " + std::to_string(y);
			break;
		case 1:
			x = rand() % 80 + 20;
			y = rand() % 40 + 13;
			while (y > x) {
				y = rand() % 40 + 13;
			}
			Solution = x - y;
			Question += std::to_string(x) + " - " + std::to_string(y);
			break;
		case 2:
			x = rand() % 30 + 1;
			y = rand() % 20 + 1;
			Solution = x * y;
			Question += std::to_string(x) + " * " + std::to_string(y);
			break;
		case 3:
			x = rand() % 80 + 1;
			y = rand() % 40 + 1;
			while (x % y != 0) {
				y = rand() % 50 + 1;
			}
			Solution = x / y;
			Question += std::to_string(x) + " / " + std::to_string(y);
		default:
			break;
	}
	st = clock();
	return Question;
}

int Enemy::Time_passed() {
	return clock() - st;
}


double Enemy::TimeLeft_to_TotalTime() {
	return double(this->Time_passed()) / double(this->time_for_answer * CLOCKS_PER_SEC);
}
bool Enemy::Check_answer(std::string ans) {
	ans.erase(0, 1);
	ans.erase(0, 1);
	return ans == std::to_string(Solution); 
}

bool Enemy::IsEnemy() {
	return true;
}


void Enemy::render(sf::RenderWindow& window) {
	window.draw(Sprites[cur]);
}
