#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <ctime>

class Entity {
 public:
	bool IsAlive() { return hp_ > 0; };
	virtual bool IsEnemy() = 0;

	void set_hp(int n) { hp_ = n; };
	void set_Max_hp(int n) { Max_hp = n; };
	void hp_damage(int n) { hp_ = std::max(0, hp_ - n); };
	int get_hp() { return hp_; };
	int get_max_hp() { return Max_hp; };
	double Percent_of_hp() { return double(hp_) / Max_hp; };
	
	void set_damage(int n) { damage_ = n; };
	int get_damage() { return damage_ + rand() % 10 + 1; };
	virtual void render(sf::RenderWindow& window);
	Entity();
 protected:
	sf::Texture Head;
 private:
	 int hp_;
	 int Max_hp;
	 std::wstring name;
	 int damage_;
};

