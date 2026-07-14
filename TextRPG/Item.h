#pragma once
#include <iostream>
#include <string>

using namespace std;

struct Item
{
private:
    string name;
    int price;

public:
    void printInfo() {
        cout << name << " (" << price << "G)" << endl;
    };

    string getName() {
        return name;
    }

    int getPrice() {
        return price;
    }
    
    void setName(string InName) {
        name = InName;
    };
    
    void setPrice(int InPrice) {
        price = InPrice;
    };
};