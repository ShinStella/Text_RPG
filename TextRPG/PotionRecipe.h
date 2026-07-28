#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <format>
#include "Item.h"

using namespace std;

struct PotionRecipe
{
private:
	string name;
	int price;
	int value;
	ConsumableType consumableType;
	vector<pair<string, int>> ingredients;

public:
	PotionRecipe(string name, int price, int value, ConsumableType consumableType, const vector<pair<string, int>>& ingredients = {})
		: name(name), price(price), value(value), consumableType(consumableType), ingredients(ingredients) {
	};

	void printPotionInfo() {
		string result = "(";

		result = accumulate(ingredients.begin(), ingredients.end(), result, [](string a, pair<string, int>& p) {
			return format("{} {} x{},", a, p.first, p.second);
			//return a + p.first + " x" + to_string(p.second) + ", ";
			});

		result.erase(result.end() - 1);
		result += ")";

		cout << name << " " << result << endl;
	};

	void setName(string InName) {
		name = InName;
	};
	
	void setIngredient(string name, int count) {
		ingredients.push_back({ name, count });
	};

	string getName() const {
		return name;
	};

	int getPrice() const {
		return price;
	}

	int getValue() const {
		return value;
	}

	ConsumableType getConsumableType() const {
		return consumableType;
	}

	const vector<pair<string, int>>& getIngredients() const {
		return ingredients;
	};
};