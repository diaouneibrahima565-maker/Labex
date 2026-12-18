#include <iostream>
#include <string>
#include <vector>
#include <system_error>

#include "concept.h"
#include "menu.h"
#include "library.h"
#include "storage.h"
#include "database.h"

using namespace std;

int main()
{
    displayHeader();
    vector<Concept> library;

    error_code error;
    bool fileExists = libraryExists(error);

    if (error)
    {
        cout << "Unable to check library file." << endl;
        return 1;
    }

    if (fileExists)
    {
        if (!loadLibrary(library))
        {
            cout << "Unable to load saved library." << endl;
            return 1;
        }
    }

    else
    {
        initializeLibrary(library);
        cout << "Default library initialized." << endl;
    }

    sqlite3 *db = nullptr;

    if (!openDatabase(db, "labex.db"))
    {
        return 1;
    }

    if (!initializeDatabase(db))
    {
        closeDatabase(db);
        return 1;
    }

    if (!closeDatabase(db))
    {
        return 1;
    }

    bool running = true;
    string choice;

    while (running)
    {
        displayMenu();

        if (!getline(cin, choice))
        {
            break;
        }

        if (choice == "1")
        {
            browseLibrary(library);
        }

        else if (choice == "2")
        {
            string query;

            cout << "Enter a concept to search: ";

            if (!getline(cin, query))
            {
                break;
            }

            searchConcept(library, query);
        }

        else if (choice == "3")
        {
            addConcept(library);
        }

        else if (choice == "4")
        {
            displayAbout();
        }

        else if (choice == "5")
        {
            saveLibrary(library);
        }

        else if (choice == "6")
        {
            cout << "Thank you for using Labex. Comeback anytime.";
            running = false;
        }

        else
        {
            cout << "Invalid option. Try again." << endl;
        }

        cout << endl;
    }

    return 0;
}