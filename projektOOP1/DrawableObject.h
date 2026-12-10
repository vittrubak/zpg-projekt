/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

#include "Model.h"
#include "ShaderProgram.h"
#include "TransformationComponent.h"
#include "Material.h"
#include "Texture.h"
#include <memory>
#include <vector>

class Light;

class DrawableObject
{
public:
    DrawableObject(Model* model, ShaderProgram* shaderProgram);

    void draw() const;

    void setTransformation(std::shared_ptr<TransformationComponent> tc);
    void setMaterial(std::shared_ptr<Material> newMaterial);
    void setTexture(std::shared_ptr<Texture> newTexture);
    void addTexture(std::shared_ptr<Texture> newTexture);

    void update(float time);

    void setID(int newID);
    int getID() const;

    void setRemovable(bool value);
    bool isRemovable() const;

    void setLight(Light* newLight);
    Light* getLight() const;
private:
    int id = 0;
    Light* light = nullptr;
    bool removable = true;
    Model* model;
    ShaderProgram* shaderProgram;
    std::shared_ptr<TransformationComponent> transformation;
    std::shared_ptr<Material> material;
    std::vector<std::shared_ptr<Texture>> textures;
};
