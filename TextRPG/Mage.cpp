#include "Mage.h"
#include "Monster.h"

void Mage::init()
{
	cout << "* You became a Mage!(MP + 30)" << endl;

	mp += 30;
	maxMp += 30;

	printAttackMessage();
}

void Mage::attack(Monster* monster)
{
	int damage = max(1, power - monster->getDefence());

	cout << "[Mage] Fires a fireball! -> " << damage << " damage to " << monster->getName() << "!" << endl;

	monster->damaged(damage);
}

void Mage::printAttackMessage()
{
	cout << "* Fires a fireball!" << endl;
}
