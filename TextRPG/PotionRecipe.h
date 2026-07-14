#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <format>

using namespace std;

struct PotionRecipe
{
private:
	string name;
	vector<pair<string, int>> ingredients;

public:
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

	string getName() {
		return name;
	};

	vector<pair<string, int>> getIngredients() {
		return ingredients;
	};

	void setName(string InName) {
		name = InName;
	};
	
	void setIngredient(string name, int count) {
		ingredients.push_back({ name, count });
	};
};