#include "Rogue.h"

void Rogue::init()
{
	cout << "* You became a Rogue!(Attack + 30)" << endl;

	power += 30;

	printAttackMessage();
}

void Rogue::printAttackMessage()
{
	cout << "* Strikes with daggers!" << endl;
}