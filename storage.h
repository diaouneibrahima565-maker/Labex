#pragma once

#include <vector>
#include <system_error>

#include "concept.h"

void saveLibrary(const std::vector<Concept> &library);
bool loadLibrary(std::vector<Concept> &library);
bool libraryExists(std::error_code &error);