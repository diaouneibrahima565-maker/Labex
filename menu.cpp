#include <iostream>

#include "menu.h"

using namespace std;

void displayHeader()
{
    cout << "=============================" << endl;
    cout << "             Labex           " << endl;
    cout << "Programming Knowledge Library" << endl;
    cout << "Version 0.3.0" << endl;
    cout << "=============================" << endl;
    cout << endl;
}

void displayMenu()
{
    cout << "MAIN MENU" << endl;

    cout << endl;
    cout << "1. Browse library" << endl;
    cout << "2. Search concept" << endl;
    cout << "3. Add concept" << endl;
    cout << "4. About Labex" << endl;
    cout << "5. Refresh library" << endl;
    cout << "6. Exit" << endl;
    cout << endl;
    cout << "Select an option: ";
}

void displayAbout()
{
    cout << "ABOUT LABEX" << endl;
    cout << endl;
    cout << "LABEX" << endl;
    cout << "version: 0.3.0" << endl;
    cout << "Built with: C++" << endl;
    cout << "Purpose: Learning and exploring programming languages." << endl;
    cout << "Ecosystem: Steadyglen" << endl;
}