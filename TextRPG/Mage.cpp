#include "Mage.h"

void Mage::init()
{
	cout << "* You became a Mage!(MP + 30)" << endl;

	mp += 30;

	printAttackMessage();
}

void Mage::printAttackMessage()
{
	cout << "* Fires a fireball!" << endl;
}
