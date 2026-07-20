#pragma once
#include "Monster.h"
class JuniorBalrog : public Monster
{
public:
	// 기본 생성
	JuniorBalrog()
		: Monster("Junior Balrog", 1000, 150, 200, 200, "Junior Balrog's Claw", 1000) { // 호출할 부모 생성자 선택
	}

	// 사용자 커스텀
	JuniorBalrog(string name, int hp, int power, int defence, int expReward, string dropItemName, int dropItemPrice)
		: Monster(name, hp, power, defence, expReward, dropItemName, dropItemPrice) {
	}

	unique_ptr<Monster> Clone() const;
	void printAttackMessage();
};

