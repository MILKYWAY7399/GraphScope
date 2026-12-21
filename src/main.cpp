#include <iostream>
#include "graph.h"
#include "json_parser.h"

int main(){
    
    JsonParser parser;
    parser.loadFile("data/dj_u_bee_stats.json");
    
    return 0;
}