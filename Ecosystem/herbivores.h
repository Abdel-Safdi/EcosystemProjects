#ifndef HERBIVORE_H
#define HERBIVORE_H


#include <vector>
#include <string>
#include "animals.h"
using namespace std;

class Herbivore : public Animal
{
    
    public:
        Herbivore(int id, int _x, int _y, int _age, int h);
        virtual void act(vector<Organism*>& allOrganisms);
        virtual string getStatus();
        virtual char getSymbol();
        ~Herbivore() {}
};

Herbivore::Herbivore(int id, int _x, int _y, int _age, int h) : Animal(id, _x, _y, _age, h){} //overloaded constructor and uses base class constructor

char Herbivore::getSymbol() //returns 'H' for Herbivore
{
    return 'H';
}

string Herbivore::getStatus()
{
    string status = "Herbivore (ID: " + to_string(getID()) + ") at (" + to_string(getX()) + ", " + to_string(getY()) + ") - Age: " + to_string(getAge()) + " --- Hunger: " + to_string(getHunger());
    return status;
}


void Herbivore::act(vector<Organism*>& allOrganisms)
{
    move(getX() + (rand() % 3) - 1, getY() + (rand() % 3) - 1); // Move randomly
    setAge(getAge() + 1);
    setHunger(getHunger() + 1);
    if(getHunger() > 6)
    {
        setAlive(false);

    }
    else if(getHunger() > 2)
    {
        // Herbivore searches for Plants to eat
        for(auto& org : allOrganisms)
        {
            Plant* plant = dynamic_cast<Plant*>(org);
            if(plant != nullptr && plant->getAlive())
            {
                // Eat the plant
                plant->setAlive(false);
                setHunger(0);
                break;
            }
        }
        

    }
}


#endif