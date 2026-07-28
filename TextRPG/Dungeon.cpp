#include "Dungeon.h"

void Dungeon::SetMonsters()
{
    Monsters.push_back(make_unique<Slime>());
    Monsters.push_back(make_unique<OrangeMushroom>());
    Monsters.push_back(make_unique<RibbonPig>());
}

void Dungeon::SetBossMonsters()
{
    BossMonsters.push_back(make_unique<JuniorBalrog>());
}

void Dungeon::SetDungeon(int DungeonFloorCount)
{
    for (int i = 1; i <= DungeonFloorCount; i++)
    {
        if (i == DungeonFloorCount)
        {
            unique_ptr<DungeonFloor> dungeonFloor = make_unique<DungeonFloor>(Monsters, i, true, BossMonsters[0]);
            DungeonFloors.push_back(move(dungeonFloor)); // 그냥 받으면 스코프 끝나고 dungeonFloor 사라져서 dangling pointer 됨
        }
        else
        {
            unique_ptr<DungeonFloor> dungeonFloor = make_unique<DungeonFloor>(Monsters, i, false);
            DungeonFloors.push_back(move(dungeonFloor)); // 그냥 받으면 스코프 끝나고 dungeonFloor 사라져서 dangling pointer 됨
        }
    }
}

void Dungeon::ClearScreen()
{
    cout << endl;
    cout << "...Press Any Key..." << endl;

    (void)_getch();

    system("cls");
}

void Dungeon::ShowStatus(Player*& InPlayer, int& GameStatus)
{
    player = InPlayer;

    const unique_ptr<DungeonFloor>& floor = DungeonFloors[CurrentDungeonFloor - 1];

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
            StartBattle(floor->GetNextRoomMonster(), GameStatus);
            break;

        case 2:
            cout << "Back to Main Menu." << endl;
            break;

        default:
            isSelected = false;
            cout << "Wrong number. Choose again." << endl;
            break;
        }
    }
}

void Dungeon::StartBattle(Monster* monster, int& GameStatus)
{
    cout << "Start Battle" << endl;

    bool isPlayerTurn = true;

    while (0 < player->getHP() && 0 < monster->getHP())
    {
        if (isPlayerTurn)
        {
            ShowPlayerTurn(monster, GameStatus);
            ClearScreen();
        }
        else
        {
            ShowMonsterTurn(monster, GameStatus);
            ClearScreen();
        }

        isPlayerTurn = !isPlayerTurn;
    }

    cout << endl;

    EndBattle(monster, GameStatus);
}

void Dungeon::EndBattle(Monster* monster, int& GameStatus)
{
    if (player->getHP() <= 0)
    {
        GameStatus = 1; // game over
    }
    else if (monster->getHP() <= 0)
    {
        int expReward = monster->getExpReward();
        Item DropItem = monster->getDropItem();

        player->setExp(expReward);

        cout << "★ Victory!" << endl;
        cout << "    -> Got: " << DropItem.getName() << "!" << endl;

        PlayerInventory->AddItem(DropItem);

        cout << endl;
        cout << "    -> +" << expReward << "EXP! (EXP: " << player->getExp() << " / " << player->getMaxExp() << ")" << endl;

        player->checkLevelUp();

        cout << endl;

        if (DungeonFloors[CurrentDungeonFloor - 1]->OnRoomCleared())
        {
            CurrentDungeonFloor += 1;

            if (DungeonFloors.size() < CurrentDungeonFloor)
            {
                GameStatus = 2; // game clear
            }
        }
    }
}

void Dungeon::ShowPlayerTurn(Monster* monster, int& GameStatus)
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
        ShowInventoryInBattle(monster, GameStatus);
        break;

    default:
        cout << "Wrong number. Choose again." << endl;
        ClearScreen();
        return ShowPlayerTurn(monster, GameStatus);
        break;
    }
}

void Dungeon::ShowMonsterTurn(Monster* monster, int& GameStatus)
{
    string playerName = player->getName();
    string playerJob = player->getJob();
    string monsterName = monster->getName();

    cout << "[ Battle Start! ] " << playerName << "(" << playerJob << ") vs " << monsterName << endl;
    cout << endl;
    cout << "--- Monster Turn ---" << endl;

    monster->attack(player);
}

void Dungeon::ShowInventoryInBattle(Monster* monster, int& GameStatus)
{
    int number{};

    PlayerInventory->PrintAllItems();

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
            return ShowPlayerTurn(monster, GameStatus);
        }
        else if (1 <= number && number <= PlayerInventory->GetSize())
        {
            const Item& item = PlayerInventory->GetItem(number - 1);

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

                PlayerInventory->RemoveItem(number - 1);
                PlayerInventory->SetEmptyBottle(1);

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

void Dungeon::PrintItemUseMessage(Item* item)
{
    item->printUseMessage();
}
