#pragma once
#include <nlohmann/json.hpp>
#include <string>

struct Node{
    std::string id;
    std::string label;
    std::string type;
    nlohmann::json properties;
    
};