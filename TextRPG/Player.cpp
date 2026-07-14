#include "Player.h"
#include "Monster.h"

void Player::printAttackMessage()
{
	// 파생 클래스에서 구현
}

void Player::printPlayerStatus()
{
	cout << "-------------------------------------------------" << endl;
	cout << "Name: " << name << " | Job: " << job << " | Lv." << level << endl;
	cout << "HP: " << hp << " | MP: " << mp << " | Attack: " << power << " | Defence : " << defence << endl;
	cout << "-------------------------------------------------" << endl;
}

void Player::attack(Monster* monster)
{
	printAttackMessage();

	int damage = max(1, power - monster->getDefence());

	cout << damage << " damage to " << monster->getName() << "!" << endl;

	monster->damaged(damage);
}

void Player::damaged(int damage)
{
	cout << "Your HP: " << hp << " -> ";

	hp -= damage;

	cout << hp;

	if (hp <= 0)
	{
		cout << " (Defeated)";
	}

	cout << endl;
}

string Player::getName()
{
	return name;
}

string Player::getJob()
{
	return job;
}

int Player::getHP()
{
	return hp;
}

void Player::setHP(int newHP)
{
	hp = newHP;
}

int Player::getPower()
{
	return power;
}

int Player::getDefence()
{
	return defence;
}
