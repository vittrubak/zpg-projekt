/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "DrawableObject.h"
#include "Transformation.h"
DrawableObject::DrawableObject(Model* model, ShaderProgram* shaderProgram)
    : model(model), shaderProgram(shaderProgram), transformation(std::make_shared<Transformation>())
{
}

void DrawableObject::draw() const
{
    shaderProgram->use();
    shaderProgram->setUniform("modelMatrix", transformation->getMatrix());
    if (material)
        material->apply(*shaderProgram);
    const char* samplerNames[] = { "textureUnitID", "textureUnitID2" };
    for (size_t i = 0; i < textures.size() && i < 2; i++)
    {
        textures[i]->bind((GLuint)i);
        shaderProgram->setUniform(samplerNames[i], (int)i);
    }
    model->draw();
}

void DrawableObject::setTransformation(std::shared_ptr<TransformationComponent> tc)
{
    transformation = tc;
}

void DrawableObject::setMaterial(std::shared_ptr<Material> newMaterial)
{
    material = newMaterial;
}

void DrawableObject::setTexture(std::shared_ptr<Texture> newTexture)
{
    textures.clear();
    textures.push_back(newTexture);
}

void DrawableObject::addTexture(std::shared_ptr<Texture> newTexture)
{
    textures.push_back(newTexture);
}

void DrawableObject::update(float time)
{
    transformation->update(time);
}

void DrawableObject::setID(int newID)
{
    id = newID;
}

int DrawableObject::getID() const
{
    return id;
}

void DrawableObject::setRemovable(bool value)
{
    removable = value;
}

bool DrawableObject::isRemovable() const
{
    return removable;
}

void DrawableObject::setLight(Light* newLight)
{
    light = newLight;
}

Light* DrawableObject::getLight() const
{
    return light;
}
