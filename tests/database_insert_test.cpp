#include <iostream>
#include <string>
#include <sqlite3.h>

#include "../concept.h"

using namespace std;

int main() {
    cout << "=============================" << endl;
    cout << "LABEX DATABASE INSERTION TEST" << endl;
    cout << "=============================" << endl;

    sqlite3 *db = nullptr;

    cout << "SQLite Version: " << sqlite3_libversion() << endl;

    Concept information;

    information.name = "struct";
    information.language = "C++";
    information.category = "Custom Data Types";
    information.definition = "Define a user-defined type that groups related members.";
    information.syntax = "struct TypeName { members; };";
    information.example = "struct Student { int id; std::string name; };";
    information.difficulty = "Beginner";
    information.source = "cppreference.com";

    int result = sqlite3_open_v2(
        "labex_write_verified.db",
        &db,
        SQLITE_OPEN_READWRITE,
        nullptr);

    if (result != SQLITE_OK) {
        cout << endl;
        cout << "Database connection failed." << endl;

        if (db != nullptr) {
            cout << sqlite3_errmsg(db) << endl;
            sqlite3_close(db);
        }

        return 1;
    }

    cout << "Databse connected successfully." << endl;
    cout << "Database: labex_write_verified.db" << endl;
    cout << "Connection: READ-WRITE" << endl;

    sqlite3_stmt *stmt = nullptr;

    const char *sql =
        "INSERT INTO concepts "
        "(name, language, category, definition, "
        "syntax, example, difficulty, source) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?);";

    result = sqlite3_prepare_v2(db,
        sql,
        -1,
        &stmt,
        nullptr);

    if (result != SQLITE_OK) {
        cout << "Failed to prepare statement." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_finalize(stmt);
        sqlite3_close(db);

        return 1;
    }

    if (sqlite3_bind_text(
            stmt, 1, information.name.c_str(),
            -1, SQLITE_TRANSIENT) != SQLITE_OK ||

        sqlite3_bind_text(
            stmt, 2, information.language.c_str(),
            -1, SQLITE_TRANSIENT) != SQLITE_OK ||

        sqlite3_bind_text(stmt, 3, information.category.c_str(),
            -1, SQLITE_TRANSIENT) != SQLITE_OK ||

        sqlite3_bind_text(stmt, 4, information.definition.c_str(),
            -1, SQLITE_TRANSIENT) != SQLITE_OK ||

        sqlite3_bind_text(stmt, 5, information.syntax.c_str(),
            -1, SQLITE_TRANSIENT) != SQLITE_OK ||

        sqlite3_bind_text(stmt, 6, information.example.c_str(),
            -1, SQLITE_TRANSIENT) != SQLITE_OK ||

        sqlite3_bind_text(stmt, 7, information.difficulty.c_str(),
            -1, SQLITE_TRANSIENT) != SQLITE_OK ||

        sqlite3_bind_text(stmt, 8, information.source.c_str(),
            -1, SQLITE_TRANSIENT) != SQLITE_OK)
    {
        cout << "Failed to bind statement." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_finalize(stmt);
        sqlite3_close(db);

        return 1;
    }

    cout << "Concept parameters bound successfully." << endl;

    result = sqlite3_step(stmt);

    if (result != SQLITE_DONE) {
        cout << "Failed to insert concept." << endl;
        cout << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }
    cout << "Concept inserted successfully." << endl;
    cout << "Concept name: " << information.name << endl;

    result = sqlite3_finalize(stmt);
    stmt = nullptr;

    if (result != SQLITE_OK)
    {
        cout << "Failed to finalize SQL statement." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_close(db);

        return 1;
    }

    result = sqlite3_close(db);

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