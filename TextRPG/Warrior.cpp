#include "Warrior.h"

void Warrior::init()
{
	cout << "* You became a Warrior!(HP + 30)" << endl;

	hp += 30;

	printAttackMessage();
}

void Warrior::printAttackMessage()
{
	cout << "* Swings a sword!" << endl;
}