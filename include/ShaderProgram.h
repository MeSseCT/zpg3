#pragma once

#include <include/gl.h>
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/mat3x3.hpp>
#include "CameraObserver.h"
#include "Material.h"
#include "Light.h"
#include <string>
#include <unordered_map>
#include <vector>

class Camera;

class ShaderProgram : public CameraObserver
{
    GLuint program;
    Camera* camera = nullptr;
    GLint normalMatrixLocation;
    GLint cameraPositionLocation;
    std::unordered_map<std::string, GLint> uniformLocations;
    GLuint createShaderFromFile(GLenum shaderType, const char* shaderFile);
    GLint getUniformLocation(const char* name);

public:
    ShaderProgram(const char* vertexFile, const char* fragmentFile);
    ~ShaderProgram();
    void setCamera(Camera* camera);
    void updateCamera(const glm::mat4& view, const glm::mat4& projection) override;
    void use();
    void setMaterial(const Material& material);
    void setPointLight(const Light& light);
    void setLights(const std::vector<Light>& lights);
    bool usesLighting() const { return normalMatrixLocation != -1; }
    void setUniform(const char* name, float value);
    void setUniform(const char* name, int value);
    void setUniform(const char* name, const glm::vec3& value);
    void setUniform(const char* name, const glm::mat4& value);
    void setUniform(const char* name, const glm::mat3& value);
};
