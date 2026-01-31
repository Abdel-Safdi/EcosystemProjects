#ifndef ECOSYSTEM_H
#define ECOSYSTEM_H


#include <vector>
#include <iostream>
#include <cctype>
#include <fstream>
#include <string>
#include <sstream>
#include "plants.h"
#include "herbivores.h"
#include "carnivores.h"
using namespace std;

class Ecosystem
{
    private:
        vector<Organism*> organisms;
        int gridWidth, gridHeight;
        int nextOrganismID;
    public:
        Ecosystem(); //default constructor
        Ecosystem(int width, int height); //overloaded constructor
        void addOrganism(); //method to add organism based on user input
        void runTurn(); //run a single turn of the ecosystem
        void displayGrid(); //display the current state of the ecosystem grid
        void saveStateToFile(string filename); //save the current state to a file
        void loadStateFromFile(string filename); //load the state from a file
        void removeDead(); //remove dead organisms from the ecosystem
        int getWidth() { return gridWidth; } //setters and getters
        int getHeight() { return gridHeight; }
        void setWidth(int w) { gridWidth = w; }
        void setHeight(int h) { gridHeight = h; }
        void printStatuses() const; // Print the statuses of all organisms

};

Ecosystem::Ecosystem() //default constructor
{
    gridWidth = 20;
    gridHeight = 20;
    nextOrganismID = 1;
    Animal::setBounds(gridWidth, gridHeight);
    Plant::setBounds(gridWidth, gridHeight);
}
Ecosystem::Ecosystem(int width, int height)//overloaded constructor
{
    gridWidth = width;
    gridHeight = height;
    nextOrganismID = 1;
    Animal::setBounds(gridWidth, gridHeight);
    Plant::setBounds(gridWidth, gridHeight);
}

void Ecosystem::printStatuses() const // Print the statuses of all organisms
{
    for (const auto& org : organisms)
    {
        cout << org->getStatus() << endl;
    }
}

void Ecosystem::addOrganism() //add organism based on user input
{
    char type;
    cout << "Organism type(P - Plants, C - Carnivore, H - Herbivore): "; //asks user for organism type
    cin >> type;
    cout << endl;
    int x; 
    int y;
    switch (toupper(type))
    {
    case 'P': //for 'P' create Plant object, for 'H' create Herbivore object, for 'C' create Carnivore object. 
    //waits for user input for coordinates and checks if they are valid.
        cout << "Input Organism Coordinates (x, y) - Grid Size is (" << gridWidth << ", " << gridHeight << "): ";
        cin >> x;
            while (x > gridWidth || x < 0)
        {
            cout << "Invalid coordinates. Please enter x (0 to " << gridWidth << "): ";
            cin >> x;
        }
            cout << ", ";
        cin >> y;
        while (y > gridHeight || y < 0)
        {
            cout << "Invalid coordinates. Please enter x (0 to " << gridHeight << "): ";
            cin >> x;
        }
        cout << endl;
        organisms.push_back(new Plant(nextOrganismID, x, y, 0, 0));
        nextOrganismID++;
        break;
    case 'H':
        cout << "Input Organism Coordinates (x, y) - Grid Size is (" << gridWidth << ", " << gridHeight << "): ";
        cin >> x;
            while (x > gridWidth || x < 0)
        {
            cout << "Invalid coordinates. Please enter x (0 to " << gridWidth << "): ";
            cin >> x;
        }
            cout << ", ";
        cin >> y;
        while (y > gridHeight || y < 0)
        {
            cout << "Invalid coordinates. Please enter x (0 to " << gridHeight << "): ";
            cin >> x;
        }
        cout << endl;
        organisms.push_back(new Herbivore(nextOrganismID, x, y, 0, 0));
        nextOrganismID++;
        break;
    case 'C':
        cout << "Input Organism Coordinates (x, y) - Grid Size is (" << gridWidth << ", " << gridHeight << "): ";
        cin >> x;
            while (x > gridWidth || x < 0)
        {
            cout << "Invalid coordinates. Please enter x (0 to " << gridWidth << "): ";
            cin >> x;
        }
            cout << ", ";
        cin >> y;
        while (y > gridHeight || y < 0)
        {
            cout << "Invalid coordinates. Please enter x (0 to " << gridHeight << "): ";
            cin >> x;
        }
        cout << endl;
        organisms.push_back(new Carnivore(nextOrganismID, x, y, 0, 0));
        nextOrganismID++;
        break;
    default: //if invalid input, ask user to try again
        cout << "Invalid organism type. Try Again." << endl;
        addOrganism();
        break;
    }
}

void Ecosystem::runTurn() //run a single turn of the ecosystem by calling each organism's act method
{

    for(auto& org : organisms)
    {
        org->act(organisms);
        
    }
    removeDead();
    
}


void Ecosystem::removeDead()
{
    // Safely delete dead organisms and remove their pointers from the vector.
    for (auto it = organisms.begin(); it != organisms.end(); )
    {
        Organism* org = *it;
        if (org == nullptr || org->getAlive() == false)
        {
            delete org;
            it = organisms.erase(it);
        }
        else
        {
            ++it;
        }
    }
}


void Ecosystem::displayGrid() //display the current state of the ecosystem grid
{
    for (int i = 0; i < gridHeight; i++)
    {
        cout << "| ";
        for(int j = 0; j < gridWidth; j++)
        {
            bool found = false;
            
            for (auto& org : organisms)
            {
                if (org->getX() == j && org->getY() == i)
                {
                    cout << org->getSymbol() << " "; //display organism symbol at its coordinates
                    found = true;
                }
            }
            if (!found)
            {
                cout << ". "; //empty space
            }
            

        }

        cout << "|" << endl;
    }
    

}
void Ecosystem::saveStateToFile(string filename) //save the current state to a file
{
    ofstream outputFile(filename);

    if(outputFile.is_open())
    {
        for(auto& org : organisms)
        {
            char symbol = org->getSymbol();
            outputFile << symbol << " " << org->getID() << " " << org->getX() << " " << org->getY() << " " << org->getAge();
            
            if(symbol == 'P')
            {
                Plant* plant = dynamic_cast<Plant*>(org);
                if(plant != nullptr)
                {
                    outputFile << " " << plant->getGrowthStage(); //save growth stage for plants
                }
            }
            else if(symbol == 'H' || symbol == 'C')
            {
                Animal* animal = dynamic_cast<Animal*>(org);
                if(animal != nullptr)
                {
                    outputFile << " " << animal->getHunger(); //save hunger level for animals
                }
            }
            outputFile << " " << gridWidth << " " << gridHeight << endl; //save grid dimensions
        }
        
        outputFile.close();
    }
    else
    {
        cerr << "Error: Unable to open file " << filename << endl; //error handling
    }
    
}
void Ecosystem::loadStateFromFile(string filename) //load the state from a file
{
    
    ifstream inputFile(filename);
    if(inputFile.is_open())
    {
        string line;
        while(getline(inputFile, line)) //read each line from the file
        {

            stringstream ss(line);
            char type;
            ss >> type;
            int fileWidth, fileHeight;
            
            if(toupper(type) == 'P') //create organism based on type read from file, and set grid dimensions
            {
                int id, x, y, age, growth_stage;
                ss >> id >> x >> y >> age >> growth_stage;
                Plant* plant = new Plant(id, x, y, age, growth_stage);
                organisms.push_back(plant);
                ss >> fileWidth >> fileHeight;
                gridWidth = fileWidth;
                gridHeight = fileHeight;
                Plant::setBounds(gridWidth, gridHeight);
            }
            else if(toupper(type) == 'H')
            {
                int id, x, y, age, hunger;
                ss >> id >> x >> y >> age >> hunger;
                Herbivore* herb = new Herbivore(id, x, y, age, hunger);
                organisms.push_back(herb);
                ss >> fileWidth >> fileHeight;
                gridWidth = fileWidth;
                gridHeight = fileHeight;
                Animal::setBounds(gridWidth, gridHeight);
            }
            else if(toupper(type) == 'C')
            {
                int id, x, y, age, hunger;
                ss >> id >> x >> y >> age >> hunger;
                Carnivore* carn = new Carnivore(id, x, y, age, hunger);
                organisms.push_back(carn);
                ss >> fileWidth >> fileHeight;
                gridWidth = fileWidth;
                gridHeight = fileHeight;
                Animal::setBounds(gridWidth, gridHeight);
            }
            
        }
        
            
            
        inputFile.close();
    }

}


#endif