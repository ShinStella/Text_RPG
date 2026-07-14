#include "OrangeMushroom.h"

void OrangeMushroom::init()
{
	name = "Orange Mushroom";
	hp = 100;
	power = 50;
	defence = 50;
	dropItem.setName("Mushroom Cap");
	dropItem.setPrice(100);
}

void OrangeMushroom::printAttackMessage()
{
	cout << "Releases poisonous spores!" << endl;
}