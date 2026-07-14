#pragma once
#include <iostream>
#include <string>
#include <cmath>
#include "Item.h"

using namespace std;

class Player;

class Monster
{
protected:
	string name;
	int hp;
	int power;
	int defence;
	Item dropItem;

public:
	virtual void init() = 0;
	virtual void printAttackMessage() = 0;

	void attack(Player* player);
	void damaged(int damage);

	string getName();
	int getHP();
	void setHP(int newHP);
	int getPower();
	int getDefence();
	Item getDropItem();
};

