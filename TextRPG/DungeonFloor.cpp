#include "DungeonFloor.h"

void DungeonFloor::InitRooms()
{
	for (const unique_ptr<Monster>& monsterElem : monsters)
	{
		unique_ptr<Monster> roomMonster = monsterElem->Clone();
		roomMonster->SetHP(roomMonster->getHP() * floor);
		roomMonster->SetMaxHP(roomMonster->getMaxHP() * floor);
		roomMonster->SetPower(roomMonster->getPower() * floor);
		roomMonster->SetDefence(roomMonster->getDefence() * floor);
		roomMonster->SetExpReward(roomMonster->getExpReward() * floor);

		rooms.push_back(move(roomMonster)); // 그냥 받으면 스코프 끝나고 roomMonster 사라져서 dangling pointer 됨
	}
}

void DungeonFloor::PrintFloorInfo()
{
	cout << "[ Dungeon Floor " << floor << " ]" << endl;
	cout << endl;

	for (int i = 0; i < roomCount - 1; i++)
	{
		PrintRoomInfo(i);
	}

	if (isBossExist && nextRoom == roomCount - 1)
	{
		cout << endl;
		PrintBossRoomInfo();
	}
	else if (!isBossExist)
	{
		PrintRoomInfo(roomCount - 1);
	}
}

void DungeonFloor::PrintRoomInfo(int index)
{
	Monster* monster = rooms[index].get();
	cout << "Room " << index + 1 << ": ";

	if (index <= nextRoom)
	{
		cout << monster->getName() << "    (HP " << monster->getMaxHP() << ", Attack " << monster->getPower() << ")";

		if (index < nextRoom)
		{
			cout << "  -> Clear!" << endl;
		}
		else if (index == nextRoom)
		{
			cout << "  -> Next" << endl;
		}
	}
	else
	{
		cout << "???    (HP ???, Attack ???)" << endl;
	}
}

void DungeonFloor::PrintBossRoomInfo()
{
	Monster* boss = rooms[nextRoom].get();

	cout << "★ Boss Room Unlocked!" << endl;
	cout << "Boss " << boss->getName() << " appears! (HP " << boss->getHP() << ", Attack " << boss->getPower() << ", Defence " << boss->getDefence() << ")" << endl;
}

bool DungeonFloor::OnRoomCleared()
{
	PrintRoomClearMessage();

	if (nextRoom == roomCount - 1)
	{
		return true;
	}
	else
	{
		nextRoom += 1;
		return false;
	}
}

void DungeonFloor::PrintRoomClearMessage()
{
	Monster* monster = rooms[nextRoom].get();
	cout << monster->getName() << " defeated!" << endl;
}

const int DungeonFloor::GetRoomCount() const
{
	return roomCount;
}

const int DungeonFloor::GetNextRoom() const
{
	return nextRoom;
}

Monster* DungeonFloor::GetNextRoomMonster() const
{
	return rooms[nextRoom].get();
}
