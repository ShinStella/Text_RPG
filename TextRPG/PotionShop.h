#pragma once

#include <iostream>
#include <conio.h>
#include <algorithm>
#include <vector>
#include <map>
#include <string>
#include "PotionRecipe.h"
#include "Inventory.h"

using namespace std;

class PotionShop
{
private:
	vector<PotionRecipe> PotionRecipes;
	map<string, int> PotionStock;
	Inventory<Item>* PlayerInventory;

public:
	PotionShop(Inventory<Item>& InPlayerInventory) {
		PlayerInventory = &InPlayerInventory;
		SetPotionRecipes();
	}

	void SetPotionRecipes();
	void ClearScreen();

	void ShowMenu(bool& isExitShop);
	void ShowAllPotionRecipes();
	void SearchByPotionName(string name);
	void SearchByPotionIngredient(string ingredient);
	void PrintPotionOption(const vector<PotionRecipe>& printedPotionRecipes);
	void SellPotion(PotionRecipe potionRecipe);
	void ReturnPotion(string name);
	void GetStock(string name);
	void BuyItem(Item item);
};

