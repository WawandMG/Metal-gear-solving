#include "Entity.h"

Entity::Entity() {
	hp_ = 100;
	Max_hp = 100;
	damage_ = 20;
	Head.create(240, 400);
	//Head.loadFromFile("Hero_1.png");
};

void Entity::render(sf::RenderWindow& window) {
	sf::Sprite S;
	S.setTexture(Head);
	S.setPosition(100, 460);
	window.draw(S);
}
