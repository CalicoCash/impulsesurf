#ifndef IMPULSESURF_JSON_PARSE_H
#define IMPULSESURF_JSON_PARSE_H

#include <string> //for general string stuff
#include <memory> //for shared ptr
#include <stdexcept> //for custom exception throwing
using namespace std;

#include "json_fwd.hpp" //forward declarations of json stuff
#include "../map.h"
#include "../cyberdeck.h"
using nlohmann::json;

json fileToJson(string fileName);
void affirmJsonContains(json& thisJson, string field, string jsonName);
Map parseJsonFileToMap(string);
shared_ptr<Floor> parseJsonToFloor(json&, int, string);
Cyberdeck parseJsonFileToCyberdeck(string fileName);

class JsonReadException : public runtime_error {
    public:
        explicit JsonReadException(const string& message)
            : runtime_error(message) {}
};

#endif