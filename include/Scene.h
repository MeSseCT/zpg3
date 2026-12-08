#pragma once

#include "DrawableObject.h"
#include <vector>

class Scene
{
public:
    std::vector<DrawableObject> objects;

    void add(const DrawableObject& object);
    DrawableObject* findByID(unsigned int id);
    void removeByID(unsigned int id);
    void draw(float time);
};
