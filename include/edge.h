#pragma once
#include <string>

struct Edge{
    std::string source;
    std::string target;
    std::string type;
    double weight = 1.0;
};