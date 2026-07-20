#pragma once
#include "Player.h"

class Warrior : public Player
{
public:
	Warrior(string name, string job, int hp, int mp, int power, int defence)
		: Player(name, job, hp, mp, power, defence)
	{
	};

	void init();
	void attack(Monster* monster);
	void printAttackMessage();
};

