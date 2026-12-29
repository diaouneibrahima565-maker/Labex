#pragma once

#include <string>
#include <sqlite3.h>
#include <vector>

#include "concept.h"

bool openDatabase(sqlite3 *&db, const std::string &filename);
bool initializeDatabase(sqlite3 *db);
bool closeDatabase(sqlite3 *&db);
bool insertDatabaseConcept(sqlite3 *db, const Concept &entry);
bool loadDatabaseConcepts(sqlite3 *db, std::vector<Concept> &library);