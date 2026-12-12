#pragma once

#include <string>
#include <vector>

#include "concept.h"

void displayConcept(const Concept &concept_D);
void searchConcept(const std::vector<Concept> &library, const std::string &query);
void browseLibrary(const std::vector<Concept> &library);
void addConcept(std::vector<Concept> &library);
void initializeLibrary(std::vector<Concept> &library);