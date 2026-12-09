#include "ShaderProgram.h"
#include "Camera.h"
#include <glm/gtc/type_ptr.hpp>

//Include the standard C++ headers  
#include <stdlib.h>
#include <stdio.h>
#include <fstream>
#include <string>
#include <iterator>
#include <iostream>



GLuint ShaderProgram::createShaderFromFile(GLenum shaderType, const char* shaderFile)
{
	GLuint shaderID = glCreateShader(shaderType);
	if (shaderID == 0)
	{
		std::cout << "Unable to create shader" << std::endl;
		exit(EXIT_FAILURE);
	}

	std::ifstream file(shaderFile);
	if (!file.is_open())
	{
		std::cout << "Unable to open file " << shaderFile << std::endl;
		glDeleteShader(shaderID);
		exit(-1);
	}
	std::string shaderCode((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
	const char* source = shaderCode.c_str();
	glShaderSource(shaderID, 1, &source, nullptr);
	glCompileShader(shaderID);

	GLint success;
	glGetShaderiv(shaderID, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		char infoLog[1024];
		glGetShaderInfoLog(shaderID, sizeof(infoLog), nullptr, infoLog);
		std::cout << "Shader failed:\n" << infoLog << std::endl;
		glDeleteShader(shaderID);
		exit(1);
	}
	return shaderID;
}

ShaderProgram::ShaderProgram(const char* vertexFile, const char* fragmentFile)
{
    GLuint vertexShader = createShaderFromFile(GL_VERTEX_SHADER, vertexFile);
    GLuint fragmentShader = createShaderFromFile(GL_FRAGMENT_SHADER, fragmentFile);
    program = glCreateProgram();
    glAttachShader(program, fragmentShader);
    glAttachShader(program, vertexShader);
    glLinkProgram(program);

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success)
    {
        char infoLog[1024];
        glGetProgramInfoLog(program, sizeof(infoLog), nullptr, infoLog);
        std::cout << "Program failed:\n" << infoLog << std::endl;
        exit(EXIT_FAILURE);
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    normalMatrixLocation = glGetUniformLocation(program, "normalMatrix");
    cameraPositionLocation = glGetUniformLocation(program, "cameraPosition");
}

ShaderProgram::~ShaderProgram()
{
    if (camera != nullptr)
        camera->removeObserver(this);
    glDeleteProgram(program);
}

void ShaderProgram::use()
{
    glUseProgram(program);
}

void ShaderProgram::setMaterial(const Material& material)
{
    glUniform3fv(getUniformLocation("material.ambient"), 1, glm::value_ptr(material.ambient));
    glUniform3fv(getUniformLocation("material.diffuse"), 1, glm::value_ptr(material.diffuse));
    glUniform3fv(getUniformLocation("material.specular"), 1, glm::value_ptr(material.specular));
    glUniform1f(getUniformLocation("material.shininess"), material.shininess);
}

void ShaderProgram::setCamera(Camera* camera)
{
    if (this->camera == camera)
        return;
    if (this->camera != nullptr)
        this->camera->removeObserver(this);
    this->camera = camera;
    if (camera != nullptr)
        camera->addObserver(this);
    else
        updateCamera(glm::mat4(1.0f), glm::mat4(1.0f));
}

void ShaderProgram::updateCamera(const glm::mat4& view, const glm::mat4& projection)
{
    use();
    setUniform("viewMatrix", view);
    setUniform("projectionMatrix", projection);
    if (camera != nullptr)
        glUniform3fv(cameraPositionLocation, 1, glm::value_ptr(camera->getPosition()));
}

void ShaderProgram::setLights(const std::vector<Light>& lights)
{
    // Must match MAX_LIGHTS in multilight.frag.
    const int maxLights = 16;
    use();
    int index = 0;
    for (const Light& light : lights)
    {
        if (!light.enabled)
            continue;

        if (index >= maxLights)
            break;

        std::string name = "lights[" + std::to_string(index) + "].";
        setUniform((name + "type").c_str(), (int)light.type);
        setUniform((name + "position").c_str(), light.position);
        setUniform((name + "direction").c_str(), glm::normalize(light.direction));
        setUniform((name + "color").c_str(), light.color);
        setUniform((name + "intensity").c_str(), light.intensity);
        setUniform((name + "attenuation").c_str(), light.attenuation);
        setUniform((name + "innerCutoff").c_str(), light.innerCutoff);
        setUniform((name + "outerCutoff").c_str(), light.outerCutoff);
        index++;
    }
    setUniform("numberOfLights", index);
}

void ShaderProgram::setPointLight(const Light& light)
{
    use();
    setUniform("light.position", light.position);
    setUniform("light.color", light.color * light.intensity);
    setUniform("light.attenuation", light.attenuation);
}

GLint ShaderProgram::getUniformLocation(const char* name)
{
    auto found = uniformLocations.find(name);
    if (found != uniformLocations.end())
        return found->second;

    GLint location = glGetUniformLocation(program, name);
    uniformLocations.emplace(name, location);
    if (location == -1)
        std::cout << "Uniform not found: " << name << std::endl;
    return location;
}

void ShaderProgram::setUniform(const char* name, float value)
{
    GLint location = getUniformLocation(name);
    if (location != -1)
        glUniform1f(location, value);
}

void ShaderProgram::setUniform(const char* name, int value)
{
    GLint location = getUniformLocation(name);
    if (location != -1)
        glUniform1i(location, value);
}

void ShaderProgram::setUniform(const char* name, const glm::vec3& value)
{
    GLint location = getUniformLocation(name);
    if (location != -1)
        glUniform3f(location, value.x, value.y, value.z);
}

void ShaderProgram::setUniform(const char* name, const glm::mat4& value)
{
    GLint location = getUniformLocation(name);
    if (location != -1)
        glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
}

void ShaderProgram::setUniform(const char* name, const glm::mat3& value)
{
    GLint location = getUniformLocation(name);
    if (location != -1)
        glUniformMatrix3fv(location, 1, GL_FALSE, glm::value_ptr(value));
}
