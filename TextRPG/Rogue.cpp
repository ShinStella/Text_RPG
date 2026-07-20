#include "Rogue.h"
#include "Monster.h"

void Rogue::init()
{
	cout << "* You became a Rogue!(Attack + 30)" << endl;

	power += 30;

	printAttackMessage();
}

void Rogue::attack(Monster* monster)
{
	int damage = max(1, power / 5 - monster->getDefence());

	cout << "[Rogue] Stabs dagger! -> " << damage << " damage to " << monster->getName() << "! (x5)" << endl;

	monster->damaged(damage * 5);
}

void Rogue::printAttackMessage()
{
	cout << "* Strikes with daggers!" << endl;
}