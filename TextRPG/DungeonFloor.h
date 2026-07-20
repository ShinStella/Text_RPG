#pragma once
#include <iostream>
#include <vector>
#include "Monster.h"

class DungeonFloor
{
private:
	vector<unique_ptr<Monster>> rooms;
	vector<unique_ptr<Monster>> monsters;
	int floor;
	int roomCount;
	int nextRoom;
	bool isBossExist;

public:
	DungeonFloor(const vector<unique_ptr<Monster>>& InMonsters, int floor, bool isBossExist, const unique_ptr<Monster>& bossMonster = nullptr)
		: floor(floor),  nextRoom(0), isBossExist(isBossExist) {
		for (const unique_ptr<Monster>& monster : InMonsters)
		{
			unique_ptr<Monster> newMonster = monster->Clone();
			monsters.push_back(move(newMonster)); // 그냥 받으면 스코프 끝나고 newMonster 사라져서 dangling pointer 됨
		}

		if (bossMonster)
		{
			roomCount = (int)InMonsters.size() + 1;
			unique_ptr<Monster> boss = bossMonster->Clone();
			monsters.push_back(move(boss));
		}
		else
		{
			roomCount = (int)InMonsters.size();
		}

		InitRooms();
	};

	void InitRooms();
	void PrintFloorInfo();
	void PrintRoomInfo(int index);
	void PrintBossRoomInfo();
	bool OnRoomCleared();
	void PrintRoomClearMessage();

	const int GetRoomCount() const;
	const int GetNextRoom() const;
	Monster* GetNextRoomMonster() const;
};

