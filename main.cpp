#include <iostream>
#include <string>
#include <vector>

#include "concept.h"
#include "menu.h"
#include "library.h"
#include "storage.h"
#include "database.h"

using namespace std;

static bool executeStartupSQL(sqlite3 *db, const char *sql)
{
    const int result = sqlite3_exec(
        db,
        sql,
        nullptr,
        nullptr,
        nullptr);

    if (result != SQLITE_OK)
    {
        cout << sqlite3_errmsg(db) << endl;
        return false;
    }

    return true;
}

static bool prepareLibrary(sqlite3 *db, vector<Concept> &library)
{
    if (!loadDatabaseConcepts(db, library))
    {
        return false;
    }

    // Read the database initialization version

    sqlite3_stmt *stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db,
        "PRAGMA user_version;",
        -1,
        &stmt,
        nullptr);

    if (result != SQLITE_OK)
    {
        sqlite3_finalize(stmt);
        return false;
    }

    result = sqlite3_step(stmt);

    if (result != SQLITE_ROW)
    {
        sqlite3_finalize(stmt);
        return false;
    }

    int version = sqlite3_column_int(stmt, 0);

    if (sqlite3_finalize(stmt) != SQLITE_OK)
    {
        return false;
    }

    // Database already initialized

    if (version == 1)
    {
        return true;
    }

    if (version != 0)
    {
        cout << "Unsupported database version." << endl;
        return false;
    }

    bool needsSeeding = library.empty();

    vector<Concept> seedLibrary;

    if (needsSeeding)
    {
        if (!loadLibrary(seedLibrary) || seedLibrary.empty())
        {
            cout << "Unable to load seed library." << endl;
            return false;
        }
    }

    if (!executeStartupSQL(db, "BEGIN TRANSACTION;"))
    {
        return false;
    }

    // Seed a new database

    if (needsSeeding)
    {
        for (const Concept &entry : seedLibrary)
        {
            if (!insertDatabaseConcept(db, entry))
            {
                executeStartupSQL(db, "ROLLBACK;");
                return false;
            }
        }

        if (!loadDatabaseConcepts(db, library) ||
            library.size() != seedLibrary.size())
        {
            executeStartupSQL(db, "ROLLBACK;");
            return false;
        }
    }

    // Mark database as initialized

    if (!executeStartupSQL(db, "PRAGMA user_version = 1;"))
    {
        executeStartupSQL(db, "ROLLBACK;");
        return false;
    }

    if (!executeStartupSQL(db, "COMMIT;"))
    {
        executeStartupSQL(db, "ROLLBACK;");
        return false;
    }

    return true;
}

int main()
{
    displayHeader();

    vector<Concept> library;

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

    if (!prepareLibrary(db, library))
    {
        cout << "Unable to prepare library." << endl;

        closeDatabase(db);
        return 1;
    }

    bool running = true;
    string choice;

    // Your existing while loop continues here.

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
            Concept newConcept;

            if (readConcept(newConcept)) {
                if (insertDatabaseConcept(db, newConcept)) {
                    if (!loadDatabaseConcepts(db, library)) {
                        cout << "Concept saved, but library refresh failed." << endl;
                        closeDatabase(db);
                        return 1;
                    }
                    cout << "Concept added successfully!" << endl;
                    cout << "Total concepts: " << library.size() << endl;
                }
                else {
                    cout << "Unable to save concept." << endl;
                }
            }
        }

        else if (choice == "4")
        {
            displayAbout();
        }

        else if (choice == "5")
        {
            if (loadDatabaseConcepts(db, library)) {
                cout << "Library refreshed successfully." << endl;
            }
            else {
                cout << "Unable to refresh library." << endl;
            }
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

    if (!closeDatabase(db)) {
        return 1;
    }

    return 0;
}