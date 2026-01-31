#ifndef ANIMALS_H
#define ANIMALS_H

#include "organisms.h"
#include <vector>
using namespace std;

class Animal : public Organism //Animal class derived from Organism base class, is derived further into Herbivore and Carnivore classes.
{
    private:
        int hunger;
    protected:
        
    public:
        // Grid bounds shared by all animals. Set by `Ecosystem` at startup.
        inline static int maxWidth = 20;
        inline static int maxHeight = 20;
        inline static void setBounds(int w, int h) { maxWidth = w; maxHeight = h; } // Set grid bounds
        Animal(int id, int _x, int _y, int _age, int h); //overloaded constructor
        void move(int new_x, int new_y);
        virtual int getHunger(); //setters and getters
        virtual void setHunger(const int value) {hunger = value;} //sets hunger level for when they eat and it resets/increases.
        virtual void act(vector<Organism*>& allOrganisms) = 0;
        virtual ~Animal() {}
};

Animal::Animal(int id, int _x, int _y, int _age, int h) : Organism(id, _x, _y, _age) //overloaded constructor and uses base class constructor
{
    hunger = h;
}

void Animal::move(int new_x, int new_y) //Animals move so they need to check bounds on the grid and move to hunt/eat.
{
    // Check lower bounds and upper bounds (exclusive upper bound)
    if(new_x < 0) new_x = 0;
    if(new_y < 0) new_y = 0;
    if(new_x >= maxWidth) new_x = maxWidth - 1;
    if(new_y >= maxHeight) new_y = maxHeight - 1;
    if(new_x >= 0 && new_y >= 0 && new_x < maxWidth && new_y < maxHeight)
    {
        setX(new_x);
        setY(new_y);
    }
}

int Animal::getHunger()
{
    return hunger;
}

#endif