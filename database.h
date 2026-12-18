#pragma once

#include <string>
#include <sqlite3.h>

bool openDatabase(sqlite3 *&db, const std::string &filename);
bool initializeDatabase(sqlite3 *db);
bool closeDatabase(sqlite3 *&db);