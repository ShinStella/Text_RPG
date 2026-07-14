#include "Monster.h"
#include "Player.h"

void Monster::attack(Player* player)
{
	printAttackMessage();
	
	int damage = max(1, power - player->getDefence());

	cout << "You took " << damage << " damage!" << endl;

	player->damaged(damage);
}

void Monster::damaged(int damage)
{
	cout << name << " HP: " << hp << " -> ";

	hp -= damage;

	cout << hp;

	if (hp <= 0)
	{
		cout << " (Dead)";
	}

	cout << endl;
}

string Monster::getName()
{
	return name;
}

int Monster::getHP()
{
	return hp;
}

void Monster::setHP(int newHP)
{
	hp = newHP;
}

int Monster::getPower()
{
	return power;
}

int Monster::getDefence()
{
	return defence;
}

Item Monster::getDropItem()
{
	return dropItem;
}
