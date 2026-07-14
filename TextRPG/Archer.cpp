#include "Archer.h"

void Archer::init()
{
	cout << "* You became a Archer!(Defence + 30)" << endl;

	defence += 30;

	printAttackMessage();
}

void Archer::printAttackMessage()
{
	cout << "* Fires an arrow!" << endl;
}