#ifndef PLANTS_H
#define PLANTS_H

#include <vector>
#include <string>
#include "organisms.h"
using namespace std;

class Plant : public Organism //derives from Organism base class
{
    private:
        int growth_stage;
    public:
        inline static int maxWidth = 20;
        inline static int maxHeight = 20;
        inline static void setBounds(int w, int h) { maxWidth = w; maxHeight = h; } // Set grid bounds
        Plant(int id, int _x, int _y, int _age, int g);
        virtual void act(vector<Organism*>& allOrganisms); //act method decides the plant's behavior each turn, it can't move like Animals.
        virtual char getSymbol(); //returns 'P' for Plant
        virtual string getStatus(); //returns string with plant info (age, coordinates, etc.)
        void setGrowthStage(int stage) { growth_stage = stage; }//getters and setters
        int getGrowthStage() { return growth_stage; }
        ~Plant() {}//Plant class distructor
};


Plant::Plant(int id, int _x, int _y, int _age, int g) : Organism(id, _x, _y, _age) //overloaded constructor and uses base class constructor
{
    growth_stage = g;
}



void Plant::act(vector<Organism*>& allOrganisms)
{
    setAge(getAge() + 1);
    if(growth_stage < 3) 
    { // Max growth stage is 3

        
        // increase growth stage every 3 age ticks
        if (getAge() % 3 == 0) {
            growth_stage++;
        }
    }
    else if(growth_stage == 3)
    {
        // Plant reproduces
        int new_x = getX() + (rand() % 3) - 1; // -1, 0, or +1
        int new_y = getY() + (rand() % 3) - 1; // -1, 0, or +1

        // Ensure new coordinates are within bounds
            if(new_x >= 0 && new_x <= maxWidth && new_y <= maxHeight && new_y >= 0) 
        {
            allOrganisms.push_back(new Plant(static_cast<int>(allOrganisms.size()) + 1, new_x, new_y, 0, 0));
        }
        growth_stage = 0; // Reset growth stage after reproduction
    }
    

}

char Plant::getSymbol()
{
    return 'P';
}

string Plant::getStatus()
{
    string status = "Plant (ID: " + to_string(getID()) + ") at (" + to_string(getX()) + ", " + to_string(getY()) + ") - Age: " + to_string(getAge()) + " --- Growth Stage: " + to_string(growth_stage);
    return status;
}

#endif