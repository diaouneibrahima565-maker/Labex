#include <iostream>
#include <string>
#include <sqlite3.h>

using namespace std;

int main()
{
    cout << "=================================" << endl;
    cout << "  LABEX DATABASE CONNECTION TEST " << endl;
    cout << "=================================" << endl;
    cout << endl;

    // Declare database connection pointer
    sqlite3 *db = nullptr;

    cout << "SQLite version: " << sqlite3_libversion() << endl;

    string query;

    cout << "Enter a concept to search: " << endl;

    if (!getline(cin, query))
    {
        cout << "Unable to read search query." << endl;
        return 1;
    }

    if (query.find_first_not_of(" \t\r\n") == string::npos)
    {
        cout << "Search query cannot be empty." << endl;
        return 1;
    }

    string pattern = "%" + query + "%";

    // Open the database in read-only mode
    int result = sqlite3_open_v2(
        "labex_practice.db",
        &db,
        SQLITE_OPEN_READONLY,
        nullptr);

    // Check database connection
    if (result != SQLITE_OK)
    {
        cout << endl;
        cout << "Database connection failed." << endl;

        if (db != nullptr)
        {
            cout << sqlite3_errmsg(db) << endl;
            sqlite3_close(db);
        }

        return 1;
    }

    cout << endl;
    cout << "Database connected successfully!" << endl;
    cout << "Database: labex_practice.db" << endl;
    cout << "Connection mode: Read-only" << endl;
    cout << endl;

    // Declare prepared statement pointer
    sqlite3_stmt *stmt = nullptr;

    // Define SQL query
    const char *sql = "SELECT id, name, language FROM concepts WHERE name LIKE ?;";

    // Prepare SQL statement
    result = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &stmt,
        nullptr);

    // Check statement preparation
    if (result != SQLITE_OK)
    {
        cout << "Failed to prepare SQL statement." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_finalize(stmt);
        sqlite3_close(db);

        return 1;
    }

    cout << "SQL statement prepared successfully!" << endl;
    cout << "Query: " << sql << endl;
    cout << endl;

    result = sqlite3_bind_text(
        stmt,
        1,
        pattern.c_str(),
        -1,
        SQLITE_TRANSIENT);

    if (result != SQLITE_OK)
    {
        cout << "Failed to bind search parameter." << endl;
        cout << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    cout << "Search parameter bound successfully." << endl;
    cout << endl;

    cout << "Search pattern: " << pattern << endl;
    cout << endl;

    // SQLite Integration
    cout << endl;
    cout << "DATABASE RECORDS" << endl;
    cout << "================" << endl;

    int recordsFound = 0;

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        int id = sqlite3_column_int(stmt, 0);

        const char *name = reinterpret_cast<const char *>(
            sqlite3_column_text(stmt, 1));

        const char *language = reinterpret_cast<const char *>(
            sqlite3_column_text(stmt, 2));

        cout << "ID: " << id << endl;
        cout << "Name: " << (name != nullptr ? name : "") << endl;
        cout << "Language: " << (language != nullptr ? language : "") << endl;
        cout << endl;

        recordsFound++;
    }

    if (result != SQLITE_DONE)
    {
        cout << "Failed to execute SQL statement." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_finalize(stmt);
        sqlite3_close(db);

        return 1;
    }

    // Display search summary
    if (recordsFound == 0)
    {
        cout << "No matching concepts found." << endl;
    }

    cout << "Total records retrieved: " << recordsFound << endl;
    cout << "SQL execution completed successfully." << endl;

    // Finalize the prepared statement
    result = sqlite3_finalize(stmt);

    stmt = nullptr;

    // Check statement finalization
    if (result != SQLITE_OK)
    {
        cout << "Failed to finalize SQL statement." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_close(db);

        return 1;
    }

    cout << "SQL statement finalized successfully." << endl;

    // Close the database connection
    result = sqlite3_close(db);

    // Check database closing status
    if (result != SQLITE_OK)
    {
        cout << "Failed to close the database." << endl;
        cout << sqlite3_errmsg(db) << endl;

        return 1;
    }

    db = nullptr;

    cout << "Database connection closed." << endl;

    return 0;
}