#include "Slime.h"

void Slime::init()
{
	name = "Slime";
	hp = 50;
	power = 10;
	defence = 10;
	dropItem.setName("Slime Jelly");
	dropItem.setPrice(30);
}

void Slime::printAttackMessage()
{
	cout << "Slime lunges at you!" << endl;
}