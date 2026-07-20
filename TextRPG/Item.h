#pragma once
#include <iostream>
#include <string>

using namespace std;

enum class ItemType
{
    None,
    Consumable,
    Misc,
};

enum class ConsumableType
{
    None,
    HP,
    MP,
};

struct Item
{
protected:
    string name;
    int price;
    int value;
    ItemType itemType;
    ConsumableType consumableType;

public:
    Item() {
        name = "Default";
        price = 0;
        value = 0;
        itemType= ItemType::None;
        consumableType = ConsumableType::None;
    };

    Item(string name, int price, ItemType itemType, ConsumableType consumableType = ConsumableType::None, int value = 0)
        : name(name), price(price), itemType(itemType), consumableType(consumableType), value(value) {
    };

    void printUseMessage() const {
        cout << "* " << name << " used! ";

        switch (consumableType)
        {
        case ConsumableType::HP:
            cout << "HP restored by " << value << endl;
            break;

        case ConsumableType::MP:
            cout << "MP restored by " << value << endl;
            break;

        default:
            break;
        }
    };

    void printInfo() const {
        cout << name << " (" << price << "G)" << endl;
    };

    void setName(string InName) {
        name = InName;
    };

    void setPrice(int InPrice) {
        price = InPrice;
    };

    const string getName() const {
        return name;
    };

    const int getPrice() const {
        return price;
    };

    const int getValue() const {
        return value;
    };

    const ItemType getItemType() const {
        return itemType;
    };

    const ConsumableType getConsumableType() const {
        return consumableType;
    };
};