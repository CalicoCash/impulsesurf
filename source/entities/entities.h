#ifndef IMPULSESURF_ENTITIES_H
#define IMPULSESURF_ENTITIES_H

#include <string>
#include <memory>
#include <stdexcept> //for custom exception throwing
using namespace std;

#include "entity.h"
#include "black_ice/all_black_ice.h"
#include "arch_features/all_arch_features.h"

shared_ptr<Entity> strToEntity(string name);

class EntityParseException : public runtime_error {
    public:
        explicit EntityParseException(const string& message)
            : runtime_error(message) {}
};

#endif