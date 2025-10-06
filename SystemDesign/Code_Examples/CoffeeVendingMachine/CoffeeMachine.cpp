// Design a Coffee Vending Machine

/*
    Requirements : 

        1. The coffee vending machine should support different types of coffee, such as espresso, cappuccino, and latte.
        2. Each type of coffee should have a specific price and recipe (ingredients and their quantities).
        3. The machine should have a menu to display the available coffee options and their prices.
        4. Users should be able to select a coffee type and make a payment.
        5. The machine should dispense the selected coffee and provide change if necessary.
        6. The machine should track the inventory of ingredients and notify when they are running low.
        7. The machine should handle multiple user requests concurrently and ensure thread safety.
*/

/*
    Classes, Interfaces and Enums :

        1. The Coffee class represents a coffee type with its name, price, and recipe (ingredients and their quantities).
        2. The Ingredient class represents an ingredient used in making coffee, with its name and quantity. It provides a synchronized method to update the quantity.
        3. The Payment class represents a payment made by a user, with the amount paid.
        4. The CoffeeMachine class is the main class that manages the coffee vending machine. It follows the Singleton pattern to ensure a single instance of the machine.
        5. The CoffeeMachine class initializes the coffee menu and ingredients in its constructor. It provides methods to display the menu, select a coffee, dispense coffee, and update ingredient quantities.
        6. The hasEnoughIngredients method checks if there are sufficient ingredients to make a selected coffee, while the updateIngredients method updates the ingredient quantities after dispensing a coffee.
        7. The CoffeeVendingMachine class is the entry point of the application and demonstrates the usage of the coffee vending machine. It creates an instance of the machine, displays the menu, and simulates concurrent user requests using an ExecutorService.

*/

#include <bits/stdc++.h>
using namespace std;

class Ingradient
{
    string name;
    int qty;

public:
    Ingradient(string iname, int iqty)
    {
        name = iname;
        qty = iqty;
    }

    string getName()
    {
        return this->name;
    }

    int getQty()
    {
        return this->qty;
    }

    void updateQty(int amount)
    {
        qty += amount;
    }
};

class Coffee
{
    string name;
    int price;
    map<Ingradient*, int> reciepe;

public:

    Coffee(string cName, int cPrice, map<Ingradient*, int> cReciepe){
        this->name = cName;
        this->price = cPrice;
        this->reciepe = cReciepe;
    }

    string getName(){
        return this->name;
    }

    int getPrice(){
        return this->price;
    }

    map<Ingradient*, int> getReciepe(){
        return this->reciepe;
    }
};

class Payment{
    int amount;

    public: 
    Payment(int amt){
        this->amount = amt;
    }

    int getAmount(){
        return this->amount;
    }
};

class CoffeeMachine{
    static CoffeeMachine* instance;
    vector<Coffee* > menu;
    map<string, Ingradient*> ingradients;

    CoffeeMachine(CoffeeMachine &other) = delete;
    void operator=(const CoffeeMachine &) = delete;

    CoffeeMachine(){
        menu.clear();
        ingradients.clear();

        initializeIngradients();
        intitializeMenu();
    }

    bool hasEnoughIngradients(Coffee* coffee){
        for(auto &it : coffee->getReciepe()){
            int required = it.second;
            auto ingradient = it.first;

            if(ingradient->getQty() < required){
                return false;
            }
        }

        return true;
    }

    void upgradeIngradients(Coffee* coffee){
        for(auto &it : coffee->getReciepe()){
            int required = it.second;
            auto ingradient = it.first;

            ingradient->updateQty(-required);
            if(ingradient->getQty() < 3){
                cout << "\nLow Qty Alert for " << ingradient->getName() << endl;
            }
        }
    }

public: 
    static CoffeeMachine* getInstance(){
        if(!instance){
            instance = new CoffeeMachine();
        }
        return instance;
    }

    void initializeIngradients(){
        ingradients["coffee"] = new Ingradient("coffee",10);
        ingradients["water"] = new Ingradient("water",10);
        ingradients["milk"] = new Ingradient("milk",10);
    }

    void intitializeMenu(){
        map<Ingradient* , int> espressoReciepe;
        espressoReciepe[ingradients["coffee"]] = 1;
        espressoReciepe[ingradients["water"]] = 1;
        menu.push_back(new Coffee("Espresso", 3, espressoReciepe));

        map<Ingradient*, int> cappuccinotReciepe;
        cappuccinotReciepe[ingradients["coffee"]] = 1;
        cappuccinotReciepe[ingradients["water"]] = 1;
        cappuccinotReciepe[ingradients["milk"]] = 1;
        menu.push_back(new Coffee("Cappuccino", 5, cappuccinotReciepe));
    }

    void displayMenu(){
        cout << "----------------------Menu For Today----------------------" << endl;
        for(auto &coffee : menu){
            cout << coffee->getName() << "       : " << coffee->getPrice() << "Rs\n" << endl;
        }
    }

    Coffee* selectCoffee(string name){
        for(auto &coffee : menu){
            if(name == coffee->getName()){
                return coffee;
            }
        }

        return NULL;
    }

    void dispenseCoffee(Coffee *coffee, Payment *payment){
        if(payment->getAmount() >= coffee->getPrice()){
            if(hasEnoughIngradients(coffee)){
                upgradeIngradients(coffee);

                cout << "\nDispensing Coffee.......\n";
                
                int change = payment->getAmount() - coffee->getPrice();
                if(change > 0 ){
                    cout << "\nPlease collect you change : " << change << " Rs.\n";
                }
            }
            else{
                cout << "\nNot Enough Ingradients\n";
            }
        }
        else{
            cout << "\nNot enough Payment Done.\n";
        }
    }

};

CoffeeMachine* CoffeeMachine::instance = nullptr;

int main()
{
    CoffeeMachine* machine = CoffeeMachine::getInstance();

    machine->displayMenu();

    Coffee* espresso = machine->selectCoffee("Espresso");
    machine->dispenseCoffee(espresso, new Payment(3));

    return 0;
}
