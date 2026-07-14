#pragma once
#include <iostream>
#include <string>
#include <cmath>

using namespace std;

class Monster;

class Player
{
protected:
	string name;
	string job;
	int level;
	int hp;
	int mp;
	int power;
	int defence;

public:
	Player(string name, string job, int hp, int mp, int power, int defence)
		: name(name), job(job), hp(hp), mp(mp), power(power), defence(defence) {
		level = 1;
	};
	virtual ~Player() {};

	virtual void init() = 0;
	virtual void printAttackMessage();
	
	void printPlayerStatus();
	void attack(Monster* monster);
	void damaged(int damage);

	string getName();
	string getJob();
	int getHP();
	void setHP(int newHP);
	int getPower();
	int getDefence();
};

