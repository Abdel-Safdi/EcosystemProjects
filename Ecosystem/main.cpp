#include "ecosystem.h"
#include <iostream>
#include <cctype>
#include <string>
using namespace std;

int main()
{
    int height = 20;
    int width = 20;
    char choice;
    Ecosystem eco(width, height); //calls the user class 'Ecosystem'

    while(tolower(choice) != 'x') //main menu loop
    {
        cout << "______________________________________" << endl;
        cout << "|  Menu Options:                     |" << endl << "|  Set custom grid dimensions (d)    |" << endl;
        cout << "|  Add organism (a)                  |" << endl << "|  Run simulation turn (r)           |" << endl;
        cout << "|  Display grid (g)                  |" << endl << "|  Save ecosystem state to file (s)  |" << endl;
        cout << "|  Load ecosystem state from file (l)|" << endl << "|  Print all Organism statuses (p)   |" << endl; 
        cout << "|  Exit program (x)                  |" << endl;
        cout << "______________________________________" << endl;
        cout << "Please enter your choice: ";
        cin >> choice;
        switch (tolower(choice)) //switch case for menu options
        {
        case 'd':
            cout << "Please enter the grid height: ";
            cin >> height;
            cout << "Please enter the grid width: ";
            cin >> width;
            eco = Ecosystem(width, height);
            break;
        case 'a':
            eco.addOrganism();
            break;
        case 'r':
            int turns;
            cout << "Enter number of turns to simulate: ";
            cin >> turns;
            for(int i = 0; i < turns; i++)
            {
                eco.runTurn();
                cout << "After turn " << (i + 1) << ":" << endl;
                eco.displayGrid();
                cout << endl;
            }
            break;
        case 'g':
        eco.displayGrid();
            break;
        case 's':
            {
                string filename;
                cout << "Enter filename to save state: ";
                cin >> filename;
                eco.saveStateToFile(filename);
            }
            break;
        case 'l':
            {
                string filename;
                cout << "Enter filename to load state: ";
                cin >> filename;
                eco.loadStateFromFile(filename);
            }
            break;
        case 'p':
            eco.printStatuses();
            break;
        case 'x':
            return 0;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
            break;
        }
    }
    return 0;
}