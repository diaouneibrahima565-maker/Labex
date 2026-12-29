#pragma once

#include <cstdint>
#include <string>

struct Concept
{
    std::string name;
    std::string language;
    std::string category;
    std::string definition;
    std::string syntax;
    std::string example;
    std::string difficulty;
    std::string source;

    std::int64_t id = 0;
};
