#include "PotionShop.h"

void PotionShop::SetPotionRecipes()
{
    vector<string> FisrtIngredients = { "Clean Water", "Slime Jelly" };
    vector<string> SecondIngredients = { "Herb", "Berry" };
    vector<int> Counts = { 1, 2, 3 };
    map<string, string> Nickname = { {"Clean Water", "Holy"}, {"Herb", "MP"}, {"Berry","HP"}, {"Slime Jelly", "Gelatinous"} , {"1", "Lesser"}, {"2", "Basic"}, {"3", "Greater"} };

    string potionName{};
    int price{};
    int value{};
    ConsumableType consumableType = ConsumableType::None;

    for (string FisrtIngredient : FisrtIngredients)
    {
        for (string SecondIngredient : SecondIngredients)
        {
            for (int Count : Counts)
            {
                potionName = format("{} {} {} Potion", Nickname[to_string(Count)], Nickname[FisrtIngredient], Nickname[SecondIngredient]);
                price = (Count * 2 - 1) * 10;
                value = (Count * 2 - 1) * 10;

                if (Nickname[SecondIngredient] == "HP")
                {
                    consumableType = ConsumableType::HP;
                }
                else if (Nickname[SecondIngredient] == "MP")
                {
                    consumableType = ConsumableType::MP;
                }

                PotionRecipe potionRecipe(potionName, price, value, consumableType);
                potionRecipe.setIngredient(FisrtIngredient, 1);
                potionRecipe.setIngredient(SecondIngredient, Count);

                PotionRecipes.push_back(potionRecipe);
                PotionStock.emplace(potionName, 3); // 재고 3 고정
            }
        }
    }
}

void PotionShop::ClearScreen()
{
    cout << endl;
    cout << "...Press Any Key..." << endl;

    (void)_getch();

    system("cls");
}

void PotionShop::ShowMenu(Inventory<Item>& InPlayerInventory, bool& isExitShop)
{
    PlayerInventory = &InPlayerInventory;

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
        ClearScreen();
        break;

    case 2:
        cout << "Search potion name: ";
        cin >> potionName;

        SearchByPotionName(potionName); // potionName 포함하면 출력
        ClearScreen();
        break;

    case 3:
        cout << "Search ingredient: ";
        cin >> potionIngredient;

        SearchByPotionIngredient(potionIngredient); // potionIngredient 포함하면 출력
        ClearScreen();
        break;

    case 0:
        isExitShop = true;
        cout << "Back to main menu." << endl;
        break;
    }
}

void PotionShop::ShowAllPotionRecipes()
{
    int index{};

    cout << "Show all recipes" << endl;

    for (PotionRecipe potionRecipe : PotionRecipes)
    {
        cout << index + 1 << ". ";
        potionRecipe.printPotionInfo();

        index += 1;
    }

    PrintPotionOption(PotionRecipes);
}

void PotionShop::SearchByPotionName(string name)
{
    int count{};
    string potionName{};
    vector<PotionRecipe> printedPotionRecipes{};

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
            cout << count << ". ";
            potionRecipe.printPotionInfo();

            printedPotionRecipes.push_back(potionRecipe); // 새 배열에 추가
        }
    }

    if (count != 0)
    {
        cout << "Found " << count << " recipes." << endl;

        PrintPotionOption(printedPotionRecipes);
    }
    else
    {
        cout << "Not found." << endl;
    }
}

void PotionShop::SearchByPotionIngredient(string ingredient)
{
    int count{};
    string potionIngredient{};
    vector<pair<string, int>> ingredients{};
    vector<PotionRecipe> printedPotionRecipes{};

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
                cout << count << ". ";
                potionRecipe.printPotionInfo();

                printedPotionRecipes.push_back(potionRecipe); // 새 배열에 추가

                break;
            }
        }
    }

    if (count != 0)
    {
        cout << "Found " << count << " recipes." << endl;

        PrintPotionOption(printedPotionRecipes);
    }
    else
    {
        cout << "Not found." << endl;
    }
}

void PotionShop::PrintPotionOption(const vector<PotionRecipe>& printedPotionRecipes)
{
    int number1{};
    int number2{};
    bool isSelected1{};
    bool isSelected2{};

    while (!isSelected1)
    {
        cout << endl;
        cout << "Choose: ";
        cin >> number1;
        cout << endl;

        if (1 <= number1 && number1 <= printedPotionRecipes.size())
        {
            isSelected1 = true;

            cout << "You selected \"" << printedPotionRecipes[number1 - 1].getName() << "\"" << endl;
            cout << "----- Options -----" << endl;
            cout << "1. Dispense potion" << endl;
            cout << "2. Return empty bottle" << endl;
            cout << "0. Go Back" << endl;
        }
        else
        {
            cout << "Wrong number. Choose again." << endl;
        }
    }

    while (!isSelected2)
    {
        isSelected2 = true;

        cout << endl;
        cout << "Choose: ";
        cin >> number2;
        cout << endl;

        switch (number2)
        {
        case 1:
            SellPotion(PotionRecipes[number1 - 1]);
            break;

        case 2:
            ReturnPotion(PotionRecipes[number1 - 1].getName());
            break;

        case 0:
            break;

        default:
            isSelected2 = false;
            cout << "Wrong number. Choose again." << endl;
            break;
        }
    }
}

void PotionShop::SellPotion(PotionRecipe potionRecipe)
{
    int count = PotionStock[potionRecipe.getName()];
    Item potion(potionRecipe.getName(), potionRecipe.getPrice(), ItemType::Consumable, potionRecipe.getConsumableType(), potionRecipe.getValue());

    if (count == 0)
    {
        cout << "    -> Dispense failed: out of stock!" << endl;
    }
    else
    {
        PotionStock[potionRecipe.getName()] -= 1;
        cout << "    -> Dispense " << potionRecipe.getName() << "  (stock: " << PotionStock[potionRecipe.getName()] << ")" << endl;
        PlayerInventory->AddItem(potion);
    }
}

void PotionShop::ReturnPotion(string name)
{
    int count = PotionStock[name];

    if (count == 3)
    {
        cout << "    -> Return empty bottle faild: full of stock!" << endl;
    }
    else if (0 <= count && count < 3)
    {
        if (PlayerInventory->GetEmptyBottle() == 0)
        {
            cout << "    -> Return empty bottle faild: you don't have any empty bottle!" << endl;
        }
        else
        {
            PlayerInventory->SetEmptyBottle(-1);
            cout << "    -> Return empty bottle  (stock: " << ++PotionStock[name] << ")" << endl;
        }
    }
}

void PotionShop::GetStock(string name)
{
    cout << name << "stock: " << PotionStock[name] << endl;
}

void PotionShop::BuyItem(Item item)
{
}
