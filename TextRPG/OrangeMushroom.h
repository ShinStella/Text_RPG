#pragma once
#include "Monster.h"

class OrangeMushroom : public Monster
{
public:
	// 기본 생성
	OrangeMushroom()
		: Monster("Orange Mushroom", 100, 50, 50, 50, "Mushroom Cap", 100) { // 호출할 부모 생성자 선택
	}

	// 사용자 커스텀
	OrangeMushroom(string name, int hp, int power, int defence, int expReward, string dropItemName, int dropItemPrice)
		: Monster(name, hp, power, defence, expReward, dropItemName, dropItemPrice) {
	}

	unique_ptr<Monster> Clone() const;
	void printAttackMessage();
};

