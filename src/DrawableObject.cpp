#include "DrawableObject.h"
#include "Translation.h"
#include "Rotation.h"
#include "Scale.h"
#include "CompositeTransformation.h"
#include <glm/gtc/matrix_inverse.hpp>

DrawableObject::DrawableObject(Model* model, ShaderProgram* shader, glm::vec3 position,
                               float scale, glm::vec3 color, bool vertexColors,
                               Texture* texture)
    : model(model), shader(shader), texture(texture), position(position), scale(scale),
      color(color), vertexColors(vertexColors)
{
}

void DrawableObject::draw(float time)
{
    glStencilFunc(GL_ALWAYS, id, 0xFF);
    glStencilMask(0xFF);

    Translation translation(position);
    Rotation rotate(rotation, glm::vec3(0.0f, 1.0f, 0.0f));
    Scale resize{glm::vec3(scale)};
    //  T * R * S  right to left
    CompositeTransformation combined;
    combined.add(&translation);
    combined.add(&rotate);
    combined.add(&resize);
    // the assigned transformation is applied first: T * R * S * assigned.
    if (transformation != nullptr)
        combined.add(transformation);
    modelMatrix = combined.getMatrix(time);

    shader->use();
    shader->setUniform("fragmentColor", color);
    if (shader->usesLighting())
    {
        shader->setMaterial(material);
        shader->setUniform("useTexture", texture != nullptr ? 1 : 0);
    }
    if (isTree)
        shader->setUniform("isTree", 1);
    
    if (texture != nullptr)
    {
        texture->bind(0);
        shader->setUniform("textureUnitID", 0);
        shader->setUniform("textureScale", textureScale);
    }
    else
        shader->setUniform("useVertexColor", vertexColors ? 1 : 0);

    for (const ModelPart& part : model->parts)
    {
        glm::mat4 partMatrix = modelMatrix * part.localMatrix;
        shader->setUniform("modelMatrix", partMatrix);
        if (shader->usesLighting())
            shader->setUniform("normalMatrix", glm::transpose(glm::inverse(glm::mat3(partMatrix))));
        model->draw(part.firstVertex, part.vertexCount);
    }
    if (isTree)
        shader->setUniform("isTree", 0);
    glUseProgram(0);
}
