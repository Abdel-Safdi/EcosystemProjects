#ifndef ORGANISMS_H
#define ORGANISMS_H

#include <vector>
#include <string>
using namespace std;

class Organism //abstract base class
{
    private:
        int organismID;
        int x, y;
        int age;
        bool isAlive;
    public:
        Organism(int id, int _x, int _y, int _age);
        virtual void act(vector<Organism*>& allOrganisms) = 0; //act method to be overridden, decides the organism's behavior each turn 
        virtual string getStatus(); //returns string with organism info
        virtual ~Organism() {} // virtual destructor
        virtual int getID() {return organismID;} //getters and setters
        virtual int getX() { return x; }
        virtual int getY() { return y; }
        virtual int getAge() { return age; }
        virtual bool getAlive() { return isAlive; }
        virtual char getSymbol() = 0;
        virtual void setAlive(bool status) { isAlive = status; } //sets alive status for when age or hunger reaches limit. Or if another organism eats it.
        virtual void setAge(int value) { age = value; }
        virtual void setX(int value) { x = value; }
        virtual void setY(int value) { y = value; }
};


Organism::Organism(int id, int _x, int _y, int _age) //overloaded constructor
{
    organismID = id;
    x = _x;
    y = _y;
    age = _age;
    isAlive = true;
}


string Organism::getStatus() //returns string with organism info
{
    string status = "Organism (ID: " + to_string(organismID) + ") at (" + to_string(x) + ", " + to_string(y) + ") - Age: " + to_string(age);
    return status;
}

#endif