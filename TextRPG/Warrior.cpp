#include "Warrior.h"
#include "Monster.h"

void Warrior::init()
{
	cout << "* You became a Warrior!(HP + 30)" << endl;

	hp += 30;
	maxHp += 30;

	printAttackMessage();
}

void Warrior::attack(Monster* monster)
{
	int damage = max(1, power - monster->getDefence());

	cout << "[Warrior] Swings a sword! -> " << damage << " damage to " << monster->getName() << "!" << endl;

	monster->damaged(damage);
}

void Warrior::printAttackMessage()
{
	cout << "* Swings a sword!" << endl;
}