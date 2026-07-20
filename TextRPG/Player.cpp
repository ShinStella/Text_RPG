#include "Player.h"
#include "Monster.h"

void Player::printAttackMessage()
{
	// 파생 클래스에서 구현
}

void Player::printPlayerStatus()
{
	cout << "------------------------------------------------------" << endl;
	cout << "Name: " << name << " | Job: " << job << " | Lv." << level << " | Exp: " << exp << endl;
	cout << "HP: " << hp << " | MP: " << mp << " | Attack: " << power << " | Defence: " << defence << endl;
	cout << "------------------------------------------------------" << endl;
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


void Player::checkLevelUp()
{
	if (maxExp <= exp)
	{
		levelUp();
	}
}

void Player::levelUp()
{
	cout << endl;
	cout << "... Level up condition met" << endl;
	cout << "    ->Level Up! Lv." << level << " -> Lv." << ++level << endl;
	cout << "    -> HP +" << levelUpHpIncrease << ", MP +" << levelUpMpIncrease << ", Attack +" << levelUpPowerIncrease << ", Defence +" << levelUpDefenceIncrease << endl;

	exp = 0;
	setMaxHP(levelUpHpIncrease);
	setHP(maxHp);
	setMaxMP(levelUpMpIncrease);
	setMP(maxMp);
	power += levelUpPowerIncrease;
	defence += levelUpDefenceIncrease;

	levelUpHpIncrease += 10;
	levelUpMpIncrease += 5;
	levelUpPowerIncrease += 5;
	levelUpDefenceIncrease += 5;
}

void Player::setExp(int expChange)
{
	exp += expChange;
}

void Player::setHP(int HPChange)
{
	hp = max(0, hp + HPChange);
	hp = min(maxHp, hp);
}

void Player::setMaxHP(int MaxHPChange)
{
	maxHp += MaxHPChange;
}

void Player::setMP(int MPChange)
{
	mp = max(0, mp + MPChange);
	mp = min(maxMp, mp);
}

void Player::setMaxMP(int MaxMPChange)
{
	maxMp += MaxMPChange;
}

string Player::getName()
{
	return name;
}

string Player::getJob()
{
	return job;
}

int Player::getLevel()
{
	return level;
}

int Player::getExp()
{
	return exp;
}

int Player::getMaxExp()
{
	return maxExp;
}

int Player::getHP()
{
	return hp;
}

int Player::getMaxHP()
{
	return maxHp;
}

int Player::getMP()
{
	return mp;
}

int Player::getMaxMP()
{
	return maxMp;
}

int Player::getPower()
{
	return power;
}

int Player::getDefence()
{
	return defence;
}
