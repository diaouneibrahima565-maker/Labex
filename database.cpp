#include <iostream>
#include <string>
#include <vector>

#include "database.h"

using namespace std;

// ========================================
// DATABASE CONNECTION
// ========================================

bool openDatabase(sqlite3 *&db, const string &filename)
{
    if (db != nullptr)
    {
        cout << "Database connection already exists." << endl;
        return false;
    }

    int result = sqlite3_open_v2(
        filename.c_str(),
        &db,
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE,
        nullptr);

    if (result != SQLITE_OK)
    {
        cout << "Connection to database failed." << endl;

        if (db != nullptr)
        {
            cout << sqlite3_errmsg(db) << endl;
            sqlite3_close(db);
            db = nullptr;
        }

        return false;
    }

    cout << "Database connected successfully." << endl;

    return true;
}

// ========================================
// DATABASE INITIALIZATION
// ========================================

bool initializeDatabase(sqlite3 *db)
{
    if (db == nullptr)
    {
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

    if (result != SQLITE_OK)
    {
        cout << "Failed to initialize database." << endl;
        cout << sqlite3_errmsg(db) << endl;

        return false;
    }

    cout << "Database initialized successfully." << endl;

    return true;
}

// ========================================
// DATABASE CONNECTION CLEANUP
// ========================================

bool closeDatabase(sqlite3 *&db)
{
    if (db == nullptr)
    {
        return true;
    }

    int result = sqlite3_close(db);

    if (result != SQLITE_OK)
    {
        cout << "Failed to close database." << endl;
        cout << sqlite3_errmsg(db) << endl;

        return false;
    }

    db = nullptr;

    cout << "Database connection closed." << endl;

    return true;
}

// ========================================
// INSERT CONCEPT
// ========================================

bool insertDatabaseConcept(sqlite3 *db, const Concept &entry)
{
    if (db == nullptr)
    {
        cout << "No active database connection." << endl;
        return false;
    }

    sqlite3_stmt *stmt = nullptr;

    const char *sql = R"(
        INSERT INTO concepts (
            name,
            language,
            category,
            definition,
            syntax,
            example,
            difficulty,
            source
        )
        VALUES (?, ?, ?, ?, ?, ?, ?, ?);
    )";

    // Prepare SQL statement

    int result = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &stmt,
        nullptr);

    if (result != SQLITE_OK)
    {
        cout << "Failed to prepare statement." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_finalize(stmt);

        return false;
    }

    // Bind concept properties

    if (sqlite3_bind_text(stmt, 1, entry.name.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 2, entry.language.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 3, entry.category.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 4, entry.definition.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 5, entry.syntax.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 6, entry.example.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 7, entry.difficulty.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 8, entry.source.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK)
    {
        cout << "Failed to bind statement." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_finalize(stmt);

        return false;
    }

    // Execute SQL statement

    result = sqlite3_step(stmt);

    if (result != SQLITE_DONE)
    {
        cout << "Failed to insert concept." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_finalize(stmt);

        return false;
    }

    // Finalize statement

    result = sqlite3_finalize(stmt);

    if (result != SQLITE_OK)
    {
        cout << "Failed to finalize statement." << endl;
        cout << sqlite3_errmsg(db) << endl;

        return false;
    }

    return true;
}

// ========================================
// LOAD DATABASE CONCEPTS
// ========================================

bool loadDatabaseConcepts(sqlite3 *db, vector<Concept> &library)
{
    if (db == nullptr)
    {
        cout << "No active database connection." << endl;
        return false;
    }

    vector<Concept> loadedConcepts;

    sqlite3_stmt *stmt = nullptr;

    const char *sql = R"(
        SELECT id, name, language, category,
               definition, syntax, example,
               difficulty, source
        FROM concepts
        ORDER BY id ASC;
    )";

    // Prepare SQL statement

    int result = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &stmt,
        nullptr);

    if (result != SQLITE_OK)
    {
        cout << "Failed to prepare statement." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_finalize(stmt);

        return false;
    }

    // Retrieve database records

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        Concept loadedConcept;

        loadedConcept.id = sqlite3_column_int64(stmt, 0);

        const char *name = reinterpret_cast<const char *>(
            sqlite3_column_text(stmt, 1));

        loadedConcept.name = (name != nullptr) ? name : "";

        const char *language = reinterpret_cast<const char *>(
            sqlite3_column_text(stmt, 2));

        loadedConcept.language = (language != nullptr) ? language : "";

        const char *category = reinterpret_cast<const char *>(
            sqlite3_column_text(stmt, 3));

        loadedConcept.category = (category != nullptr) ? category : "";

        const char *definition = reinterpret_cast<const char *>(
            sqlite3_column_text(stmt, 4));

        loadedConcept.definition = (definition != nullptr) ? definition : "";

        const char *syntax = reinterpret_cast<const char *>(
            sqlite3_column_text(stmt, 5));

        loadedConcept.syntax = (syntax != nullptr) ? syntax : "";

        const char *example = reinterpret_cast<const char *>(
            sqlite3_column_text(stmt, 6));

        loadedConcept.example = (example != nullptr) ? example : "";

        const char *difficulty = reinterpret_cast<const char *>(
            sqlite3_column_text(stmt, 7));

        loadedConcept.difficulty = (difficulty != nullptr) ? difficulty : "";

        const char *source = reinterpret_cast<const char *>(
            sqlite3_column_text(stmt, 8));

        loadedConcept.source = (source != nullptr) ? source : "";

        loadedConcepts.push_back(loadedConcept);
    }

    // Verify execution status

    if (result != SQLITE_DONE)
    {
        cout << "Failed to load database concepts." << endl;
        cout << sqlite3_errmsg(db) << endl;

        sqlite3_finalize(stmt);

        return false;
    }

    // Finalize statement

    result = sqlite3_finalize(stmt);

    if (result != SQLITE_OK)
    {
        cout << "Failed to finalize statement." << endl;
        cout << sqlite3_errmsg(db) << endl;

        return false;
    }

    // Replace the original library after successful retrieval

    library = loadedConcepts;

    cout << "Database concepts loaded successfully." << endl;
    cout << "Total concepts loaded: " << library.size() << endl;

    return true;
}