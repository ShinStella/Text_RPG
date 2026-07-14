#include <iostream>
#include <conio.h>
#include <vector>
#include <map>
#include <algorithm>
#include <random>
#include "Player.h"
#include "Warrior.h"
#include "Mage.h"
#include "Rogue.h"
#include "Archer.h"
#include "Monster.h"
#include "Slime.h"
#include "OrangeMushroom.h"
#include "Item.h"
#include "PotionRecipe.h"

using namespace std;

void startGame(Player* player, string& name, int(&stat)[4]);
void endGame();
void setMonsters();
void setPotionRecipes();
void createCharacter(string& name, int(&stat)[4]);
void printStatus(const string name, const int(&stat)[4]);
void clearScreen();
void setStatus(const string name, int(&stat)[4]);
void jobSelect(Player*& player, const string name, int(&stat)[4]);
void showMainMenu(Player* player, vector<Item>& Inventory, bool& isGameEnd);
void startBattle(Player* player, bool& isGameEnd);
void showInventory(vector<Item>& Inventory);
void enterPotionShop(bool& isExitShop);
void ShowAllPotionRecipes();
void SearchByPotionName(string name);
void SearchByPotionIngredient(string ingredient);

vector<unique_ptr<Monster>> Monsters;
vector<Item> Inventory{};
vector<PotionRecipe> PotionRecipes{};

int main()
{
    Player* player{};
    string name{};

    const int SIZE = 4;
    int stat[SIZE]{}; // 0: HP, 1: MP, 2: Attack, 3: Defence

    bool isGameEnd{};

    Inventory.reserve(10);
    setMonsters();
    setPotionRecipes();

    createCharacter(name, stat);
    clearScreen();

    setStatus(name, stat);
    clearScreen();

    jobSelect(player, name, stat);
    clearScreen();

    while (!isGameEnd)
    {
        showMainMenu(player, Inventory, isGameEnd);
        clearScreen();
    }

    endGame();

    delete player;
}

void startGame(Player* player, string& name, int(&stat)[4])
{
    player = nullptr;
    name.clear();
    
    for (int index = 0; index < 4; index++)
    {
        stat[index] = 0;
    }
}

void endGame()
{
    cout << "See you again!" << endl;
}

void setMonsters()
{
    Monsters.push_back(make_unique<Slime>());
    Monsters.push_back(make_unique<OrangeMushroom>());
}

void setPotionRecipes()
{
    vector<string> FisrtIngredients = { "Clean Water", "Slime Jelly" };
    vector<string> SecondIngredients = { "Herb", "Berry" };
    vector<int> Counts = { 1, 2, 3 };
    map<string, string> Nickname = { {"Clean Water", "Holy"}, {"Herb", "MP"}, {"Berry","HP"}, {"Slime Jelly", "Gelatinous"} , {"1", "Lesser"}, {"2", "Basic"}, {"3", "Greater"} };

    string potionName{};

    for (string FisrtIngredient : FisrtIngredients)
    {
        for (string SecondIngredient : SecondIngredients)
        {
            for (int Count : Counts)
            {
                PotionRecipe potionRecipe{};
                potionName = format("{} {} {} Potion", Nickname[to_string(Count)], Nickname[FisrtIngredient], Nickname[SecondIngredient]);
                potionRecipe.setName(potionName);
                potionRecipe.setIngredient(FisrtIngredient, 1);
                potionRecipe.setIngredient(SecondIngredient, Count);

                PotionRecipes.push_back(potionRecipe);
            }
        }
    }
}

void createCharacter(string& name, int(&stat)[4])
{
    int HP{};
    int MP{};
    int power{};
    int defence{};

    cout << "===========================================" << endl;
    cout << "       [ Dungeon Escape Text RPG ]" << endl;
    cout << "===========================================" << endl;

    cout << "Enter Your Hero's Name: ";
    cin >> name;

    cout << endl;

    cout << "Enter HP and MP: ";
    
    while (cin >> HP >> MP)
    {
        if (50 < HP && 50 < MP)
        {
            break;
        }

        cout << "HP or MP is too low. Try again." << endl;
        cout << endl;
        cout << "Enter HP and MP: ";
    }

    cout << "Confirmed!" << endl << endl;

    stat[0] = HP;
    stat[1] = MP;

    cout << "Enter Attack and Defence: ";
    
    while (cin >> power >> defence)
    {
        if (50 < power && 50 < defence)
        {
            break;
        }

        cout << "Attack or Defence is too low. Try again." << endl;
        cout << endl;
        cout << "Enter Attack and Defence: ";
    }

    cout << "Confirmed!" << endl << endl;

    stat[2] = power;
    stat[3] = defence;

    cout << endl;

    printStatus(name, stat);
}

void printStatus(const string name, const int(&stat)[4])
{
    cout << "====================================" << endl;
    cout << name << "'s Stats" << endl;
    cout << "====================================" << endl;

    cout << "HP: " << stat[0] << "        MP: " << stat[1] << endl;
    cout << "Attack: " << stat[2] << "    Defence: " << stat[3] << endl;

    cout << "====================================" << endl;
}

void clearScreen()
{
    cout << endl;
    cout << "...Press Any Key..." << endl;

    (void)_getch();

    system("cls");
}

void setStatus(const string name, int(&stat)[4])
{
    int number{};
    int HPPotion = 5;
    int MPPotion = 5;
    bool isGameStart{};

    cout << "* You received 5 HP Potions and 5 MP Potions." << endl;
    cout << "============================================" << endl;
    cout << "< Character Upgrade >" << endl;
    cout << "1. HP UP       2. MP UP       3. Attack x2" << endl;
    cout << "4. Defence x2  5. Show Stats  0. Start Game" << endl;
    cout << "============================================" << endl;

    while (!isGameStart)
    {
        cout << "Choose: ";
        cin >> number;
        cout << endl;

        switch (number)
        {
        case 0:
            isGameStart = true;
            cout << "Starting the game!" << endl;
            break;

        case 1:
            if (HPPotion == 0)
            {
                cout << "You don't have any HP Potions." << endl;
            }
            else
            {
                HPPotion -= 1;
                stat[0] += 20;
                cout << "* HP increased by 20. (HP Potion used: " << HPPotion << " left)" << endl;
            }
            break;

        case 2:
            if (MPPotion == 0)
            {
                cout << "You don't have any MP Potions." << endl;
            }
            else
            {
                MPPotion -= 1;
                stat[1] += 20;
                cout << "* MP increased by 20. (MP Potion used: " << MPPotion << " left)" << endl;
            }
            break;

        case 3:
            stat[2] *= 2;
            cout << "Attack power increased by 100%." << endl;
            break;

        case 4:
            stat[3] *= 2;
            cout << "Defence increased by 100%." << endl;
            break;

        case 5:
            printStatus(name, stat);
            break;
        }
    }
}

void jobSelect(Player*& player, const string name, int(&stat)[4])
{
    int number{};
    string job{};

    cout << "< Job Selection >" << endl;
    cout << name << ", choose your job!" << endl;
    cout << "1. Warrior   2. Mage   3. Rogue   4. Archer" << endl;
    cout << "Choose : ";
    
    cin >> number;

    switch (number)
    {
    case 1:
        job = "Warrior";
        player = new Warrior(name, job, stat[0], stat[1], stat[2], stat[3]);
        break;

    case 2:
        job = "Mage";
        player = new Mage(name, job, stat[0], stat[1], stat[2], stat[3]);
        break;

    case 3:
        job = "Rogue";
        player = new Rogue(name, job, stat[0], stat[1], stat[2], stat[3]);
        break;

    case 4:
        job = "Archer";
        player = new Archer(name, job, stat[0], stat[1], stat[2], stat[3]);
        break;
    }

    player->init();
    player->printPlayerStatus();
}

void showMainMenu(Player* player, vector<Item>& Inventory, bool& isGameEnd)
{
    int number{};
    bool isExitShop{};

    cout << "=== Main Menu ===" << endl;
    cout << "1. Enter Dungeon" << endl;
    cout << "2. Check Inventory" << endl;
    cout << "3. Potion Shop" << endl;
    cout << "0. Quit" << endl;
    cout << "Choose : ";

    cin >> number;
    
    switch (number)
    {
    case 1:
        system("cls");
        startBattle(player, isGameEnd);
        break;

    case 2:
        system("cls");
        showInventory(Inventory);
        break;

    case 3:
        system("cls");
        while (!isExitShop)
        {
            enterPotionShop(isExitShop);
        }
        break;

    case 0:
        isGameEnd = true;
        cout << "Quit the game." << endl;
        break;
    }
}

void startBattle(Player* player, bool& isGameEnd)
{
    int index = rand() % (Monsters.size());
    Monster* monster = Monsters[index].get();
    monster->init();

    string playerName = player->getName();
    string playerJob = player->getJob();
    string monsterName = monster->getName();

    cout << "[ Battle Start! ] " << playerName << "(" << playerJob << ") vs " << monsterName << endl;

    bool isPlayerTurn = true;
    while (0 < player->getHP() && 0 < monster->getHP())
    {
        cout << endl;

        if (isPlayerTurn)
        {
            cout << "--- Player Turn ---" << endl;
            player->attack(monster);
        }
        else
        {
            cout << "--- Monster Turn ---" << endl;
            monster->attack(player);
        }

        isPlayerTurn = !isPlayerTurn;
    }

    cout << endl;

    if (player->getHP() <= 0)
    {
        isGameEnd = true;
        cout << "...Game Over..." << endl;
    }
    else if (monster->getHP() <= 0)
    {
        Inventory.push_back(monster->getDropItem());

        if (Inventory.size() == Inventory.capacity())
        {
            Inventory.reserve(Inventory.capacity() * 2);
        }

        cout << "★ Victory!\n  -> Got: " << monster->getDropItem().getName() << "!\n    (Will be saved to inventory in the next STEP)" << endl;
    }
}

void showInventory(vector<Item>& Inventory)
{
    int size = Inventory.size();
    int capacity = Inventory.capacity();
    int number{};

    cout << "[ Inventory (" << size << " / " << capacity << ") ]" << endl;

    for (int index = 0; index < size; index++)
    {
        number = index + 1;
        cout << number << ". ";
        Inventory[index].printInfo();
    }
}

void enterPotionShop(bool& isExitShop)
{
    int number{};
    string potionName{};
    string potionIngredient{};

    cout << "====== Potion Shop ======" << endl;
    cout << "1. Show all recipes" << endl;
    cout << "2. Search by potion name" << endl;
    cout << "3. Search by ingredient" << endl;
    cout << "0. Go back" << endl;
    cout << endl;
    cout << "Choose: ";

    cin >> number;

    switch (number)
    {
    case 1:
        ShowAllPotionRecipes();
        clearScreen();
        break;

    case 2:
        cout << "Search potion name: ";
        cin >> potionName;

        SearchByPotionName(potionName); // potionName 포함하면 출력
        clearScreen();
        break;

    case 3:
        cout << "Search ingredient: ";
        cin >> potionIngredient;

        SearchByPotionIngredient(potionIngredient); // potionIngredient 포함하면 출력
        clearScreen();
        break;

    case 0:
        isExitShop = true;
        cout << "Back to main menu." << endl;
        break;
    }
}

void ShowAllPotionRecipes()
{
    cout << "Show all recipes" << endl;

    for (PotionRecipe potionRecipe : PotionRecipes)
    {
        cout << "- ";
        potionRecipe.printPotionInfo();
    }
}

void SearchByPotionName(string name)
{
    int count{};
    string potionName{};

    transform(name.begin(), name.end(), name.begin(), [](unsigned char c) {
        return toupper(c);
        });

    for (PotionRecipe potionRecipe : PotionRecipes)
    {
        potionName = potionRecipe.getName();
        transform(potionName.begin(), potionName.end(), potionName.begin(), [](unsigned char c) {
            return toupper(c);
            });

        if (potionName.find(name) != string::npos)
        {
            count += 1;
            cout << "-> ";
            potionRecipe.printPotionInfo();
        }
    }

    if (count != 0)
    {
        cout << "Found " << count << " recipes." << endl;
    }
    else
    {
        cout << "Not found." << endl;
    }
}

void SearchByPotionIngredient(string ingredient)
{
    int count{};
    string potionIngredient{};
    vector<pair<string, int>> ingredients{};

    transform(ingredient.begin(), ingredient.end(), ingredient.begin(), [](unsigned char c) {
        return toupper(c);
        });

    for (PotionRecipe potionRecipe : PotionRecipes)
    {
        ingredients = potionRecipe.getIngredients();

        for (pair<string, int> p : ingredients)
        {
            potionIngredient = p.first;
            transform(potionIngredient.begin(), potionIngredient.end(), potionIngredient.begin(), [](unsigned char c) {
                return toupper(c);
                });

            if (potionIngredient.find(ingredient) != string::npos)
            {
                count += 1;
                cout << "-> ";
                potionRecipe.printPotionInfo();

                break;
            }
        }
    }

    if (count != 0)
    {
        cout << "Found " << count << " recipes." << endl;
    }
    else
    {
        cout << "Not found." << endl;
    }
}
