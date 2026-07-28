#pragma once

#include <iostream>
#include <conio.h>
#include "Player.h"
#include "Monster.h"
#include "Slime.h"
#include "OrangeMushroom.h"
#include "RibbonPig.h"
#include "JuniorBalrog.h"
#include "DungeonFloor.h"
#include "Item.h"
#include "Inventory.h"

class Dungeon
{
private:
	vector<unique_ptr<Monster>> Monsters;
	vector<unique_ptr<Monster>> BossMonsters;
	vector<unique_ptr<DungeonFloor>> DungeonFloors;
	int CurrentDungeonFloor;
	Player* player;
	Inventory<Item>* PlayerInventory;

public:
	Dungeon(Inventory<Item>& InPlayerInventory, int DungeonFloorCount) {
		PlayerInventory = &InPlayerInventory;
		CurrentDungeonFloor = 1;
		SetMonsters();
		SetBossMonsters();
		SetDungeon(DungeonFloorCount);
	}

	void SetMonsters();
	void SetBossMonsters();
	void SetDungeon(int DungeonFloorCount);
	void ClearScreen();

	void ShowStatus(Player*& player, int& GameStatus);
	void StartBattle(Monster* monster, int& GameStatus);
	void EndBattle(Monster* monster, int& GameStatus);
	void ShowPlayerTurn(Monster* monster, int& GameStatus);
	void ShowMonsterTurn(Monster* monster, int& GameStatus);
	void ShowInventoryInBattle(Monster* monster, int& GameStatus);
	void PrintItemUseMessage(Item* item);
};

