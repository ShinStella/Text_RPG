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
	int exp;
	int maxExp;
	int hp;
	int maxHp;
	int levelUpHpIncrease;
	int mp;
	int maxMp;
	int levelUpMpIncrease;
	int power;
	int levelUpPowerIncrease;
	int defence;
	int levelUpDefenceIncrease;

public:
	Player(string name, string job, int hp, int mp, int power, int defence)
		: name(name), job(job), hp(hp), maxHp(hp), mp(mp), maxMp(mp), power(power), defence(defence) {
		level = 1;
		exp = 0;
		maxExp = 100;
		levelUpHpIncrease = 10;
		levelUpMpIncrease = 5;
		levelUpPowerIncrease = 5;
		levelUpDefenceIncrease = 5;
	};
	virtual ~Player() {};

	virtual void init() = 0;
	virtual void attack(Monster* monster) = 0;
	virtual void printAttackMessage();
	
	void printPlayerStatus();
	
	void damaged(int damage);
	void checkLevelUp();
	void levelUp();

	void setExp(int expChange);
	void setHP(int HPChange);
	void setMaxHP(int MaxHPChange);
	void setMP(int MPChange);
	void setMaxMP(int MaxMPChange);

	string getName();
	string getJob();
	int getLevel();
	int getExp();
	int getMaxExp();
	int getHP();
	int getMaxHP();
	int getMP();
	int getMaxMP();
	int getPower();
	int getDefence();
};

