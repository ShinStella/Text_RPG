#pragma once
#include "Monster.h"
class RibbonPig : public Monster
{
public:
	// 기본 생성
	RibbonPig()
		: Monster("Ribbon Pig", 200, 100, 100, 100, "Ribbon", 200) { // 호출할 부모 생성자 선택
	}

	// 사용자 커스텀
	RibbonPig(string name, int hp, int power, int defence, int expReward, string dropItemName, int dropItemPrice)
		: Monster(name, hp, power, defence, expReward, dropItemName, dropItemPrice) {
	}

	unique_ptr<Monster> Clone() const;
	void printAttackMessage();
};

