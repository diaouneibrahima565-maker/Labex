#include "storage.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>

using namespace std;

static const string LIBRARY_FILE = "library.txt";

bool libraryExists(error_code &error)
{
    bool fileExists = filesystem::exists(LIBRARY_FILE, error);

    return fileExists;
}

void saveLibrary(const vector<Concept> &library)
{
    ofstream file(LIBRARY_FILE);

    if (!file.is_open())
    {
        std::cout << "Unable to open library file." << endl;
        return;
    }

    for (const Concept &concept_D : library)
    {
        file << concept_D.name << endl;
        file << concept_D.language << endl;
        file << concept_D.category << endl;
        file << concept_D.definition << endl;
        file << concept_D.syntax << endl;
        file << concept_D.example << endl;
        file << concept_D.difficulty << endl;
        file << concept_D.source << endl;
    }
    file.close();

    if (!file)
    {
        std::cout << "Failed to save library." << endl;
        return;
    }

    std::cout << "Library saved successfully!" << endl;
    std::cout << "Total Number of Concepts Saved: " << library.size() << endl;
}

bool loadLibrary(vector<Concept> &library)
{
    ifstream file(LIBRARY_FILE);

    if (!file.is_open())
    {
        cout << "Unable to open library file." << endl;
        return false;
    }

    vector<Concept> loadedConcepts;
    Concept loadedConcept;

    while (getline(file, loadedConcept.name))
    {
        if (!getline(file, loadedConcept.language) ||
            !getline(file, loadedConcept.category) ||
            !getline(file, loadedConcept.definition) ||
            !getline(file, loadedConcept.syntax) ||
            !getline(file, loadedConcept.example) ||
            !getline(file, loadedConcept.difficulty) ||
            !getline(file, loadedConcept.source))
        {
            cout << "Invalid or incomplete library file." << endl;
            return false;
        }

        if (loadedConcept.name.empty() ||
            loadedConcept.language.empty() ||
            loadedConcept.category.empty() ||
            loadedConcept.definition.empty() ||
            loadedConcept.syntax.empty() ||
            loadedConcept.example.empty() ||
            loadedConcept.difficulty.empty() ||
            loadedConcept.source.empty())
        {
            cout << "Invalid concept found." << endl;
            return false;
        }

        loadedConcepts.push_back(loadedConcept);
    }

    if (file.bad() || !file.eof())
    {
        cout << "Error reading library file." << endl;
        return false;
    }

    file.close();
    library = loadedConcepts;
    cout << endl;
    cout << "Library loaded successfully!" << endl;
    cout << "Total number of loaded concepts: " << loadedConcepts.size() << endl;
    return true;
}