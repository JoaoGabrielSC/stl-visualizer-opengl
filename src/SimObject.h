#pragma once
#include "Mesh.h"

class SimObject
{
public:
    virtual void update(double dt) = 0; // physics / state update
    virtual void draw() const = 0;      // render object
    virtual ~SimObject() {}
};
