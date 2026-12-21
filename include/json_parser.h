#pragma once

#include "graph.h"
#include <nlohmann/json.hpp>
#include <string>

class JsonParser{
public:
    void loadFile(const std::string& filepath);
private:
    nlohmann::json data;
};