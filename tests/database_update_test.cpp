#include <iostream>
#include <string>
#include <sqlite3.h>

using namespace std;

int main()
{
    cout << "=================================" << endl;
    cout << "   LABEX DATABASE UPDATE TEST    " << endl;
    cout << "=================================" << endl;
    cout << endl;

    sqlite3 *db = nullptr;

    cout << "SQLite Version: " << sqlite3_libversion() << endl;

    // Define update information
    const int conceptId = 4;

    const string newDefinition =
        "A user-defined type that groups related data members "
        "and member functions.";

    // Open database connection
    int result = sqlite3_open_v2(
        "labex_write_verified.db",
        &db,
        SQLITE_OPEN_READWRITE,
        nullptr);

    // Validate database connection
    if (result != SQLITE_OK)
    {
        cout << "Database connection failed." << endl;

        if (db != nullptr)
        {
            cout << sqlite3_errmsg(db) << endl;
            sqlite3_close(db);
        }

        return 1;
    }

    cout << endl;
    cout << "Database connected successfully." << endl;
    cout << "Database: labex_write_verified.db" << endl;
    cout << "Connection: READ-WRITE" << endl;
    cout << endl;

    // Declare prepared statement
    sqlite3_stmt *stmt = nullptr;

    // Define parameterized SQL query
    const char *sql =
        "UPDATE concepts "
        "SET definition = ? "
        "WHERE id = ?;";

    // Prepare SQL statement
    result = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &stmt,
        nullptr);

    // Validate statement preparation
    if (result != SQLITE_OK)
    {
        cout << "Failed to prepare SQL statement." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_finalize(stmt);
        sqlite3_close(db);

        return 1;
    }

    cout << "SQL statement prepared successfully." << endl;

    // Bind update parameters
    if (sqlite3_bind_text(
            stmt,
            1,
            newDefinition.c_str(),
            -1,
            SQLITE_TRANSIENT) != SQLITE_OK ||

        sqlite3_bind_int(
            stmt,
            2,
            conceptId) != SQLITE_OK)
    {
        cout << "Failed to bind update parameters." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_finalize(stmt);
        sqlite3_close(db);

        return 1;
    }

    cout << "Update parameters bound successfully." << endl;
    cout << endl;

    // Execute UPDATE statement
    result = sqlite3_step(stmt);

    if (result != SQLITE_DONE)
    {
        cout << "Failed to update concept." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_finalize(stmt);
        sqlite3_close(db);

        return 1;
    }

    // Verify affected records
    int affectedRows = sqlite3_changes(db);

    if (affectedRows == 0)
    {
        cout << "No matching concept found." << endl;
    }
    else
    {
        cout << "Concept updated successfully." << endl;
        cout << "Concept ID: " << conceptId << endl;
        cout << "New definition: " << newDefinition << endl;
    }

    cout << "Affected records: " << affectedRows << endl;
    cout << endl;

    // Finalize prepared statement
    result = sqlite3_finalize(stmt);

    stmt = nullptr;

    if (result != SQLITE_OK)
    {
        cout << "Failed to finalize SQL statement." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_close(db);

        return 1;
    }

    cout << "SQL statement finalized successfully." << endl;

    // Close database connection
    result = sqlite3_close(db);

    if (result != SQLITE_OK)
    {
        cout << "Failed to close database." << endl;
        cout << sqlite3_errmsg(db) << endl;

        return 1;
    }

    db = nullptr;

    cout << "Database connection closed." << endl;

    return 0;
}