#include <iostream>
#include <conio.h>
#include <Windows.h>
#include <vector>
#include <map>
#include <algorithm>
#include <random>
#include "Player.h"
#include "Inventory.h"
#include "Warrior.h"
#include "Mage.h"
#include "Rogue.h"
#include "Archer.h"
#include "Monster.h"
//#include "DungeonFloor.h"
#include "Dungeon.h"
/*#include "Slime.h"
#include "OrangeMushroom.h"
#include "RibbonPig.h"
#include "JuniorBalrog.h"*/
#include "Item.h"
#include "PotionRecipe.h"
#include "PotionShop.h"

using namespace std;

// 플레이 상태
void StartGame(Player* player, string& name, int(&stat)[4]);
void ClearGame();
void GameOver();
void EndGame();

// 화면 지우개
void ClearScreen();

// 초기 설정
//void SetMonsters();
//void SetBossMonsters();
//void SetDungeon(int DungeonFloorCount);
void SetPotion(int count, int* p_HPPotion, int* p_MPPotion);

// 게임 흐름
void CreateCharacter(string& name, int(&stat)[4]);
void PrintStatus(const string name, const int(&stat)[4]);
void SetStatus(const string name, int(&stat)[4], int& HPPotion, int& MPPotion);
void JobSelect(Player*& player, const string name, int(&stat)[4]);
void ShowMainMenu(Player* player, int& GameStatus);

// 던전
void EnterDungeon(Player* player, int& GameStatus);
/*void StartBattle(Player* player, Monster* monster, bool& isGameEnd);
void EndBattle(Player* player, Monster* monster, bool& isGameEnd);
void ShowPlayerTurn(Player* player, Monster* monster, bool& isGameEnd);
void ShowMonsterTurn(Player* player, Monster* monster, bool& isGameEnd);
void ShowInventoryInBattle(Player* player, Monster* monster, bool& isGameEnd);
void PrintItemUseMessage(Item* item);*/

// 스탯 확인
void ShowStatus(Player* player);

// 인벤토리
void ShowInventory();

// 포션 제작소
void EnterPotionShop(bool& isExitShop);

// 데이터
Player* player;
Inventory<Item> PlayerInventory;
//vector<unique_ptr<Monster>> Monsters;
//vector<unique_ptr<Monster>> BossMonsters;
//vector<unique_ptr<DungeonFloor>> Dungeon;
Dungeon dungeon(PlayerInventory, 1);
PotionShop potionShop(PlayerInventory);
//int CurrentDungeonFloor = 1;

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    string name{};

    const int SIZE = 4;
    int stat[SIZE]{}; // 0: HP, 1: MP, 2: Attack, 3: Defence

    int GameStatus{}; // 0: playing, 1: game over, 2: game clear, 3: quit

    int HPPotion{};
    int MPPotion{};

    /*SetMonsters();
    SetBossMonsters();
    SetDungeon(2);*/

    CreateCharacter(name, stat);
    ClearScreen();

    SetPotion(5, &HPPotion, &MPPotion);
    SetStatus(name, stat, HPPotion, MPPotion);
    ClearScreen();

    JobSelect(player, name, stat);
    ClearScreen();

    while (GameStatus == 0)
    {
        ShowMainMenu(player, GameStatus);
        ClearScreen();
    }

    if (GameStatus == 1)
    {
        GameOver();
    }
    else if (GameStatus == 2)
    {
        ClearGame();
    }

    EndGame();

    delete player;
}

void StartGame(Player* player, string& name, int(&stat)[4])
{
    player = nullptr;
    name.clear();

    for (int index = 0; index < 4; index++)
    {
        stat[index] = 0;
    }
}

void ClearGame()
{
    cout << "=== GAME CLEAR! ===" << endl;
}

void GameOver()
{
    cout << "...Game Over..." << endl;
}

void EndGame()
{
    cout << "See you again!" << endl;
}

void ClearScreen()
{
    cout << endl;
    cout << "...Press Any Key..." << endl;

    (void)_getch();

    system("cls");
}

/*void SetMonsters()
{
    Monsters.push_back(make_unique<Slime>());
    Monsters.push_back(make_unique<OrangeMushroom>());
    Monsters.push_back(make_unique<RibbonPig>());
}

void SetBossMonsters()
{
    BossMonsters.push_back(make_unique<JuniorBalrog>());
}*/

/*void SetDungeon(int DungeonFloorCount)
{
    for (int i = 1; i <= DungeonFloorCount; i++)
    {
        if (i == DungeonFloorCount)
        {
            unique_ptr<DungeonFloor> dungeonFloor = make_unique<DungeonFloor>(Monsters, i, true, BossMonsters[0]);
            Dungeon.push_back(move(dungeonFloor)); // 그냥 받으면 스코프 끝나고 dungeonFloor 사라져서 dangling pointer 됨
        }
        else
        {
            unique_ptr<DungeonFloor> dungeonFloor = make_unique<DungeonFloor>(Monsters, i, false);
            Dungeon.push_back(move(dungeonFloor)); // 그냥 받으면 스코프 끝나고 dungeonFloor 사라져서 dangling pointer 됨
        }
    }
}*/

void SetPotion(int count, int* p_HPPotion, int* p_MPPotion)
{
    // int* 가 아니라 int 로 값을 받으면 값을 복사한 새로운 int 변수에 값을 설정하는 것이라
    // 원래 변수의 값은 변경되지 않는다.
    *p_HPPotion = count;
    *p_MPPotion = count;
}

void CreateCharacter(string& name, int(&stat)[4])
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

    PrintStatus(name, stat);
}

void PrintStatus(const string name, const int(&stat)[4])
{
    cout << "====================================" << endl;
    cout << name << "'s Stats" << endl;
    cout << "====================================" << endl;

    cout << "HP: " << stat[0] << "        MP: " << stat[1] << endl;
    cout << "Attack: " << stat[2] << "    Defence: " << stat[3] << endl;

    cout << "====================================" << endl;
}

void SetStatus(const string name, int(&stat)[4], int& HPPotion, int& MPPotion)
{
    int number{};
    bool isGameStart{};

    cout << "* You received " << HPPotion << " HP Potions and " << MPPotion << " MP Potions." << endl;
    cout << "============================================" << endl;
    cout << "< Character Upgrade >" << endl;
    cout << "1. HP UP       2. MP UP       3. Attack x2" << endl;
    cout << "4. Defence x2  5. Show Stats  0. Start Game" << endl;
    cout << "============================================" << endl;

    while (!isGameStart)
    {
        cout << endl;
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
                PlayerInventory.SetEmptyBottle(1);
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
                PlayerInventory.SetEmptyBottle(1);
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
            PrintStatus(name, stat);
            break;

        default:
            cout << "Wrong number. Choose again." << endl;
            break;
        }
    }

    if (0 < HPPotion)
    {
        cout << endl;
        cout << "Adding the remaining HP Potion to the inventory!" << endl;

        while (HPPotion--)
        {
            Item item("HP Potion", 50, ItemType::Consumable, ConsumableType::HP, 50);

            PlayerInventory.AddItem(item);
        }
    }

    if (0 < MPPotion)
    {
        cout << endl;
        cout << "Adding the remaining MP Potion to the inventory!" << endl;

        while (MPPotion--)
        {
            Item item("MP Potion", 50, ItemType::Consumable, ConsumableType::MP, 50);

            PlayerInventory.AddItem(item);
        }
    }
}

void JobSelect(Player*& player, const string name, int(&stat)[4])
{
    int number{};
    string job{};
    bool isSelected{};

    cout << "< Job Selection >" << endl;
    cout << name << ", choose your job!" << endl;
    cout << "1. Warrior   2. Mage   3. Rogue   4. Archer" << endl;

    while (!isSelected)
    {
        cout << endl;
        cout << "Choose : ";

        cin >> number;

        isSelected = true;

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

        default:
            isSelected = false;
            cout << "Wrong number. Choose again." << endl;
            break;
        }
    }

    cout << endl;

    player->init();
    player->printPlayerStatus();
}

void ShowMainMenu(Player* player, int& GameStatus)
{
    int number{};
    bool isExitShop{};

    cout << "=== Main Menu ===" << endl;
    cout << "1. Enter Dungeon" << endl;
    cout << "2. Check Status" << endl;
    cout << "3. Check Inventory" << endl;
    cout << "4. Potion Shop" << endl;
    cout << "0. Quit" << endl;
    cout << endl;
    cout << "Choose : ";

    cin >> number;

    switch (number)
    {
    case 1:
    {
        system("cls");
        EnterDungeon(player, GameStatus);
        break;
    }
    case 2:
        system("cls");
        ShowStatus(player);
        break;

    case 3:
    {
        int choice{};
        bool isSelected{};

        system("cls");
        ShowInventory();

        cout << endl;
        cout << "----- Options -----" << endl;
        cout << "1. Sort by Name" << endl;
        cout << "2. Sort by Price" << endl;
        cout << "0. Go back" << endl;

        while (!isSelected)
        {
            cout << endl;
            cout << "Choose: ";

            cin >> choice;
            cout << endl;

            isSelected = true;

            switch (choice)
            {
            case 1:
                PlayerInventory.SortItemsByName();
                break;

            case 2:
                PlayerInventory.SortItemsByPrice();
                break;

            case 0:
                cout << "Back to Main Menu." << endl;
                break;

            default:
                isSelected = false;
                cout << "Wrong number. Choose again." << endl;
                break;
            }
        }

        break;
    }

    case 4:
        system("cls");
        while (!isExitShop)
        {
            EnterPotionShop(isExitShop);
        }
        break;

    case 0:
        GameStatus = 3;
        cout << "Quit the game." << endl;
        break;
    }
}

void EnterDungeon(Player* player, int& GameStatus)
{
    dungeon.ShowStatus(player, GameStatus);

    /*const unique_ptr<DungeonFloor>& floor = Dungeon[CurrentDungeonFloor - 1];

    floor->PrintFloorInfo();

    int number{};
    bool isSelected{};

    cout << endl;
    cout << "----- Options -----" << endl;
    cout << "1. Fight!" << endl;
    cout << "2. Later" << endl;

    while (!isSelected)
    {
        cout << endl;
        cout << "Choose: ";

        cin >> number;
        cout << endl;

        isSelected = true;

        switch (number)
        {
        case 1:
            cout << "Good luck!" << endl;
            ClearScreen();
            StartBattle(player, floor->GetNextRoomMonster(), isGameEnd);
            break;

        case 2:
            cout << "Back to Main Menu." << endl;
            break;

        default:
            isSelected = false;
            cout << "Wrong number. Choose again." << endl;
            break;
        }
    }*/
}

/*void StartBattle(Player* player, Monster* monster, bool& isGameEnd)
{
    bool isPlayerTurn = true;

    while (0 < player->getHP() && 0 < monster->getHP())
    {
        if (isPlayerTurn)
        {
            ShowPlayerTurn(player, monster, isGameEnd);
            ClearScreen();
        }
        else
        {
            ShowMonsterTurn(player, monster, isGameEnd);
            ClearScreen();
        }

        isPlayerTurn = !isPlayerTurn;
    }

    cout << endl;

    EndBattle(player, monster, isGameEnd);
}

void EndBattle(Player* player, Monster* monster, bool& isGameEnd)
{
    if (player->getHP() <= 0)
    {
        isGameEnd = true;
        GameOver();
    }
    else if (monster->getHP() <= 0)
    {
        int expReward = monster->getExpReward();
        Item DropItem = monster->getDropItem();

        player->setExp(expReward);

        cout << "★ Victory!" << endl;
        cout << "    -> Got: " << DropItem.getName() << "!" << endl;

        PlayerInventory.AddItem(DropItem);

        cout << endl;
        cout << "    -> +" << expReward << "EXP! (EXP: " << player->getExp() << " / " << player->getMaxExp() << ")" << endl;

        player->checkLevelUp();

        cout << endl;

        if (Dungeon[CurrentDungeonFloor - 1]->OnRoomCleared())
        {
            CurrentDungeonFloor += 1;

            if (Dungeon.size() < CurrentDungeonFloor)
            {
                isGameEnd = true;
                ClearGame();
            }
        }
    }
}

void ShowPlayerTurn(Player* player, Monster* monster, bool& isGameEnd)
{
    string playerName = player->getName();
    string playerJob = player->getJob();
    string monsterName = monster->getName();

    cout << "[ Battle Start! ] " << playerName << "(" << playerJob << ") vs " << monsterName << endl;
    cout << endl;

    int number{};
    int index{};

    cout << "--- Player Turn ---" << endl;
    cout << "1. Attack" << endl;
    cout << "2. Use Item" << endl;
    cout << endl;
    cout << "Choose: ";

    cin >> number;
    cout << endl;

    switch (number)
    {
    case 1:
        player->attack(monster);
        break;

    case 2:
        ShowInventoryInBattle(player, monster, isGameEnd);
        break;

    default:
        cout << "Wrong number. Choose again." << endl;
        ClearScreen();
        return ShowPlayerTurn(player, monster, isGameEnd);
        break;
    }
}

void ShowMonsterTurn(Player* player, Monster* monster, bool& isGameEnd)
{
    string playerName = player->getName();
    string playerJob = player->getJob();
    string monsterName = monster->getName();

    cout << "[ Battle Start! ] " << playerName << "(" << playerJob << ") vs " << monsterName << endl;
    cout << endl;
    cout << "--- Monster Turn ---" << endl;

    monster->attack(player);
}


void ShowInventoryInBattle(Player* player, Monster* monster, bool& isGameEnd)
{
    int number{};

    ShowInventory();

    cout << endl;
    cout << "0. Cancel" << endl;

    while (true)
    {
        cout << endl;
        cout << "Choose: ";
        cin >> number;
        cout << endl;

        if (number == 0)
        {
            cout << "Back to Choices." << endl;
            ClearScreen();
            return ShowPlayerTurn(player, monster, isGameEnd);
        }
        else if (1 <= number && number <= PlayerInventory.GetSize())
        {
            const Item& item = PlayerInventory.GetItem(number - 1);

            if (item.getItemType() == ItemType::Consumable)
            {
                item.printUseMessage();

                if (item.getConsumableType() == ConsumableType::HP)
                {
                    cout << "(" << player->getHP() << " -> ";

                    player->setHP(item.getValue());
                    cout << player->getHP() << ")" << endl;
                }
                else if (item.getConsumableType() == ConsumableType::MP)
                {
                    cout << "(" << player->getMP() << " -> ";

                    player->setMP(item.getValue());
                    cout << player->getMP() << ")" << endl;
                }

                PlayerInventory.RemoveItem(number - 1);
                PlayerInventory.SetEmptyBottle(1);

                break;
            }
            else
            {
                cout << "This item cannot be used. Choose again." << endl;
            }
        }
        else
        {
            cout << "Wrong number. Choose again." << endl;
        }
    }
}

void PrintItemUseMessage(Item* item)
{
    item->printUseMessage();
}*/

void ShowStatus(Player* player)
{
    player->printPlayerStatus();
}

void ShowInventory()
{
    PlayerInventory.PrintAllItems();
}

void EnterPotionShop(bool& isExitShop)
{
    potionShop.ShowMenu(isExitShop);
}