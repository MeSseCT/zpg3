#include "Scene.h"

void Scene::add(const DrawableObject& object)
{
    DrawableObject copy = object;
    for (unsigned int id = 1; id <= 255; id++)
    {
        if (findByID(id) == nullptr)
        {
            copy.id = id;
            objects.push_back(copy);
            return;
        }
    }
}

DrawableObject* Scene::findByID(unsigned int id)
{
    for (DrawableObject& object : objects)
        if (object.id == id)
            return &object;
    return nullptr;
}

void Scene::removeByID(unsigned int id)
{
    for (auto it = objects.begin(); it != objects.end(); ++it)
    {
        if (it->id == id)
        {
            objects.erase(it);
            return;
        }
    }
}

void Scene::draw(float time)
{
    for (DrawableObject& object : objects)
        object.draw(time);
}
