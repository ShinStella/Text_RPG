#include "Archer.h"
#include "Monster.h"

void Archer::init()
{
	cout << "* You became a Archer!(Defence + 30)" << endl;

	defence += 30;

	printAttackMessage();
}

void Archer::attack(Monster* monster)
{
	int damage = max(1, power / 3 - monster->getDefence());

	cout << "[Archer] Shoots arrow! -> " << damage << " damage to " << monster->getName() << "! (x3)" << endl;

	monster->damaged(damage * 3);
}

void Archer::printAttackMessage()
{
	cout << "* Fires an arrow!" << endl;
}