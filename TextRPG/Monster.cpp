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

void Monster::SetHP(int newHP)
{
	hp = newHP;
}

void Monster::SetMaxHP(int newMaxHP)
{
	maxHp = newMaxHP;
}

void Monster::SetPower(int newPower)
{
	power = newPower;
}

void Monster::SetDefence(int newDefence)
{
	defence = newDefence;
}

void Monster::SetExpReward(int newExpReward)
{
	expReward = newExpReward;
}

const string Monster::getName() const
{
	return name;
}

const int Monster::getHP() const
{
	return hp;
}

const int Monster::getMaxHP() const
{
	return maxHp;
}

const int Monster::getPower() const
{
	return power;
}

const int Monster::getDefence() const
{
	return defence;
}

const int Monster::getExpReward() const
{
	return expReward;
}

const Item Monster::getDropItem() const
{
	return dropItem;
}
