#include "JuniorBalrog.h"

unique_ptr<Monster> JuniorBalrog::Clone() const
{
	return make_unique<JuniorBalrog>(*this);
}

void JuniorBalrog::printAttackMessage()
{
	cout << "Junior Balrog claws at you!" << endl;
}