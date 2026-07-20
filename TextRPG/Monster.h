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
	int maxHp;
	int power;
	int defence;
	int expReward;
	Item dropItem;

public:
	// 기본 생성
	Monster()
		: name("Monster"), hp(10), maxHp(10), power(10), defence(10), expReward(10) {
		dropItem.setName("Something");
		dropItem.setPrice(10);
	}

	Monster(string name, int hp, int power, int defence, int expReward, string dropItemName, int dropItemPrice)
		: name(name), hp(hp), maxHp(hp), power(power), defence(defence), expReward(expReward) {
		dropItem.setName(dropItemName);
		dropItem.setPrice(dropItemPrice);
	}

	virtual ~Monster() = default; // virtual로 설정. 그래야 Clone()으로 인해 생성된 자식 클래스가 Monster* ptr 소멸 시 소멸됨
	
	virtual unique_ptr<Monster> Clone() const = 0; // 자식 클래스로 만든 Monster 넘기기 위함
	virtual void printAttackMessage() = 0;

	void attack(Player* player);
	void damaged(int damage);

	void SetHP(int newHP);
	void SetMaxHP(int newMaxHP);
	void SetPower(int newPower);
	void SetDefence(int newDefence);
	void SetExpReward(int newExpReward);

	const string getName() const;
	const int getHP() const;
	const int getMaxHP() const;
	const int getPower() const;
	const int getDefence() const;
	const int getExpReward() const;
	const Item getDropItem() const;
};

