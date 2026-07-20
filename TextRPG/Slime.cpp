#include "Slime.h"

unique_ptr<Monster> Slime::Clone() const
{
	return make_unique<Slime>(*this);
}

void Slime::printAttackMessage()
{
	cout << "Slime lunges at you!" << endl;
}