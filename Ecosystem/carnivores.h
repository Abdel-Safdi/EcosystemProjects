#ifndef CARNIVORE_H
#define CARNIVORE_H


#include <vector>
#include <string>
#include "animals.h"
using namespace std;

class Carnivore : public Animal
{
    
    public:
        Carnivore(int id, int _x, int _y, int _age, int h);
        virtual void act(vector<Organism*>& allOrganisms);
        virtual string getStatus();
        virtual char getSymbol();
        ~Carnivore() {}
};

Carnivore::Carnivore(int id, int _x, int _y, int _age, int h) : Animal(id, _x, _y, _age, h){} //overloaded constructor and uses base class constructor

char Carnivore::getSymbol() //returns 'C' for Carnivore
{
    return 'C';
}

string Carnivore::getStatus() //returns string with carnivore info
{
    string status = "Carnivore (ID: " + to_string(getID()) + ") at (" + to_string(getX()) + ", " + to_string(getY()) + ") - Age: " + to_string(getAge()) + " --- Hunger: " + to_string(getHunger());
    return status;
}

void Carnivore::act(vector<Organism*>& allOrganisms)
{
    move(getX() + (rand() % 3) - 1, getY() + (rand() % 3) - 1); //move randomly
    setAge(getAge() + 1);
    setHunger(getHunger() + 1);
    if(getHunger() > 6)
    {
        setAlive(false);

    }
    else if(getHunger() > 2)
    {
        // Carnivore searches for Herbivores to eat
        for(auto& org : allOrganisms)
        {
            Herbivore* herb = dynamic_cast<Herbivore*>(org);
            if(herb != nullptr && herb->getAlive())
            {
                // Eat the herbivore
                herb->setAlive(false);
                setHunger(0);
                break;
            }
            
        }
        

    }
}


#endif