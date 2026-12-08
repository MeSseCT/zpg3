#pragma once

#include "Scene.h"
#include "Camera.h"
#include "Translation.h"
#include "Rotation.h"
#include "Scale.h"
#include "CompositeTransformation.h"

class SolarSystemScene
{
    Camera camera;
    ShaderProgram sunShader;
    ShaderProgram phongShader;
    ShaderProgram blinnShader;

    Rotation earthOrbitRotation;
    Translation earthDistance;
    CompositeTransformation earthOrbit;
    Rotation earthSpin;
    Scale earthScale;
    CompositeTransformation earthTransform;

    Rotation moonOrbitRotation;
    Translation moonDistance;
    Scale moonScale;
    CompositeTransformation moonTransform;

    Rotation sunRotation;
    Scale sunScale;
    CompositeTransformation sunTransform;

    Rotation starshipOrbitRotation;
    Translation starshipDistance;
    Rotation starshipDirection;
    Scale starshipScale;
    CompositeTransformation starshipTransform;

    Rotation verticalKerbalOrbit;
    Translation verticalKerbalDistance;
    Scale kerbalScale;
    CompositeTransformation verticalKerbalTransform;

    Rotation horizontalKerbalOrbit;
    Translation horizontalKerbalDistance;
    CompositeTransformation horizontalKerbalTransform;

public:
    SolarSystemScene(Scene& scene, Model& sunModel, Model& earthModel, Model& moonModel,
                     Model& starshipModel, Model& kerbalModel);
    void resize(int width, int height);
    Camera& getCamera() { return camera; }
};
