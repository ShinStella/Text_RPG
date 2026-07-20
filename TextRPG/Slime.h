#pragma once
#include "Monster.h"

class Slime : public Monster
{
public:
	// 기본 생성
	Slime() 
		: Monster("Slime", 50, 10, 10, 30, "Slime Jelly", 30) { // 호출할 부모 생성자 선택
	};

	// 사용자 커스텀
	Slime(string name, int hp, int power, int defence, int expReward, string dropItemName, int dropItemPrice)
		: Monster(name, hp, power, defence, expReward, dropItemName, dropItemPrice) {
	};
	
	unique_ptr<Monster> Clone() const;
	void printAttackMessage();
};

