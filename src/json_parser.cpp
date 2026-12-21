#include "json_parser.h"

#include <fstream>
#include <stdexcept>
#include <iostream>

void JsonParser::loadFile(const std::string &filepath)
{
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open JSON file: " + filepath);
    }
    file >> data;
    file.close();
    std::cout << "JSON loaded successfully!\n";
}