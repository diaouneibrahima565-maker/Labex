#include <iostream>

#include "database.h"

using namespace std;

bool openDatabase(sqlite3 *&db, const string &filename) {
    if (db != nullptr) {
        cout << "Database connection already exists." << endl;
        return false;
    }

    int result = sqlite3_open_v2(
        filename.c_str(),
        &db,
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE,
        nullptr);

    if (result != SQLITE_OK) {
        cout << "Connection to database failed" << endl;
        if (db != nullptr) {
            cout << sqlite3_errmsg(db) << endl;
            sqlite3_close(db);
            db = nullptr;
        }
        return false;
    }
    cout << "Database connected successfully." << endl;
    return true;
}

bool initializeDatabase(sqlite3 *db) {
    if (db == nullptr) {
        cout << "No active database connection." << endl;
        return false;
    }

    const char *sql = R"(
        CREATE TABLE IF NOT EXISTS concepts (
            id INTEGER PRIMARY KEY,
            name TEXT NOT NULL,
            language TEXT NOT NULL,
            category TEXT NOT NULL,
            definition TEXT NOT NULL,
            syntax TEXT NOT NULL,
            example TEXT NOT NULL,
            difficulty TEXT NOT NULL,
            source TEXT NOT NULL
        );
    )";

    int result = sqlite3_exec(
        db,
        sql,
        nullptr,
        nullptr,
        nullptr);

    if (result != SQLITE_OK) {
        cout << "Failed to initialize database." << endl;
        cout << sqlite3_errmsg(db) << endl;
        return false;
    }

    cout << "Database initialized successfully." << endl;
    return true;
}

bool closeDatabase(sqlite3 *&db) {
    if (db == nullptr) {
        return true;
    }

    int result = sqlite3_close(db);
    if (result != SQLITE_OK) {
        cout << "Failed to close database." << endl;
        cout << sqlite3_errmsg(db) << endl;
        return false;
    }

    db = nullptr;
    cout << "Database connection closed." << endl;
    return true;
}