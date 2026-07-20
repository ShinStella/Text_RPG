#pragma once
#include "Player.h"

class Rogue : public Player
{
public:
	Rogue(string name, string job, int hp, int mp, int power, int defence)
		: Player(name, job, hp, mp, power, defence)
	{
	};

	void init();
	void attack(Monster* monster);
	void printAttackMessage();
};

