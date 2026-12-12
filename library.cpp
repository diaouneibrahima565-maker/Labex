#include <iostream>
#include <cctype>

#include "library.h"

using namespace std;

void displayConcept(const Concept &concept_D)
{
    cout << "Name: " << concept_D.name << endl;
    cout << "Language: " << concept_D.language << endl;
    cout << "Category: " << concept_D.category << endl;
    cout << "Definition: " << concept_D.definition << endl;
    cout << "Syntax: " << concept_D.syntax << endl;
    cout << "Example: " << concept_D.example << endl;
    cout << "Difficulty: " << concept_D.difficulty << endl;
    cout << "Source: " << concept_D.source << endl;
}

static string toLowerCase(string text)
{
    for (char &letter : text)
    {
        letter = static_cast<char>(
            tolower(static_cast<unsigned char>(letter)));
    }
    return text;
}

void searchConcept(const vector<Concept> &library, const string &query)
{
    if (query.find_first_not_of(" \t\r\n") == string::npos)
    {
        cout << "Search query cannot be empty." << endl;
        return;
    }

    string normalizedQuery = toLowerCase(query);

    int resultsFound = 0;

    for (const Concept &concept_D : library)
    {
        string normalizedName = toLowerCase(concept_D.name);
        string normalizedLanguage = toLowerCase(concept_D.language);
        string normalizedCategory = toLowerCase(concept_D.category);

        if (normalizedName.find(normalizedQuery) != string::npos ||
            normalizedLanguage.find(normalizedQuery) != string::npos ||
            normalizedCategory.find(normalizedQuery) != string::npos)
        {
            cout << "Concept found!" << endl;
            displayConcept(concept_D);
            cout << endl;
            resultsFound++;
        }
    }

    if (resultsFound == 0)
    {
        cout << "No matching concepts found." << endl;
    }

    else
    {
        cout << "Total matching concepts: " << resultsFound << endl;
    }
}

void browseLibrary(const vector<Concept> &library)
{
    cout << endl;
    cout << "PROGRAMMING LIBRARY" << endl;
    cout << "Total concepts: " << library.size() << endl;
    cout << endl;

    for (const Concept &concept_D : library)
    {
        displayConcept(concept_D);
        cout << endl;
    }
}

void addConcept(vector<Concept> &library)
{
    Concept newConcept;

    cout << "ADD NEW CONCEPT" << endl;
    cout << endl;
    cout << "Enter name of concept: ";
    if (!getline(cin, newConcept.name))
    {
        return;
    }

    cout << "Enter language of origin: ";
    if (!getline(cin, newConcept.language))
    {
        return;
    }

    cout << "Category: ";
    if (!getline(cin, newConcept.category))
    {
        return;
    }

    cout << "Definition: ";
    if (!getline(cin, newConcept.definition))
    {
        return;
    }

    cout << "Syntax: ";
    if (!getline(cin, newConcept.syntax))
    {
        return;
    }

    cout << "Example of use: ";
    if (!getline(cin, newConcept.example))
    {
        return;
    }

    cout << "What's the difficulty: ";
    if (!getline(cin, newConcept.difficulty))
    {
        return;
    }

    cout << "What's the source: ";
    if (!getline(cin, newConcept.source))
    {
        return;
    }

    if (newConcept.name.empty() ||
        newConcept.language.empty() ||
        newConcept.category.empty() ||
        newConcept.definition.empty() ||
        newConcept.syntax.empty() ||
        newConcept.example.empty() ||
        newConcept.difficulty.empty() ||
        newConcept.source.empty())
    {
        cout << "All fields are required." << endl;
        return;
    }

    library.push_back(newConcept);

    cout << "Concept added successfully!" << endl;
    cout << "Total concepts: " << library.size() << endl;
}

void initializeLibrary(vector<Concept> &library)
{
    Concept concept1;
    Concept concept2;

    concept1.name = "cout";
    concept1.language = "C++";
    concept1.category = "Input/Output";
    concept1.definition = "Displays output";
    concept1.syntax = "cout << value;";
    concept1.example = "cout << 25;";
    concept1.difficulty = "Beginner";
    concept1.source = "cppreference.com";

    concept2.name = "cin";
    concept2.language = "C++";
    concept2.category = "Input/Output";
    concept2.definition = "Reads standard input";
    concept2.syntax = "cin >> variables;";
    concept2.example = "cin >> age;";
    concept2.difficulty = "Beginner";
    concept2.source = "cppreference.com";

    library.push_back(concept1);
    library.push_back(concept2);
}