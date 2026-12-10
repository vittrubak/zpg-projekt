/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

#include <memory>
#include <string>
#include <vector>

#include <glad/gl.h>
#include <glm/vec3.hpp>

#include "ShaderProgram.h"
#include "Model.h"
#include "DrawableObject.h"
#include "Models.h"
#include "Camera.h"
#include "Light.h"
#include "CubeMap.h"
#include "BezierMove.h"

class Scene
{
public:
    ShaderProgram* addShaderProgram(const std::string& vertexPath, const std::string& fragmentPath, bool useCamera = true);
    Model* addModel(const float* vertices, GLsizei vertexCount, VertexFormat format);
    Model* addModel(const ModelData& data);
    DrawableObject* addObject(Model* model, ShaderProgram* shaderProgram);
    void render();
    void update(float time);

    Camera* getCamera();

    void setBackgroundColor(const glm::vec3& color);
    glm::vec3 getBackgroundColor() const;

    void setUniformForAll(const std::string& name, int value);

    Light* addLight(std::unique_ptr<Light> newLight);
    void setFlashlight(Light* newFlashlight);
    void toggleFlashlight();
    void setSkybox(std::shared_ptr<CubeMap> cubeMap);

    void setInsertObject(Model* model, ShaderProgram* shaderProgram);
    void insertObject(const glm::vec3& position);

    void setMovingObject(Model* model, ShaderProgram* shaderProgram, std::shared_ptr<Texture> texture);
    void addMovingObject(const glm::vec3& a, const glm::vec3& b);
    void selectObject(int id);

    void addControlPoint(DrawableObject* object, std::shared_ptr<BezierMove> curve, int index);
    bool selectControlPoint(int id);
    void moveControlPoint(const glm::vec3& position);

private:
    Camera camera; // must outlive the shader programs
    std::vector<std::unique_ptr<ShaderProgram>> shaderPrograms;
    std::vector<std::unique_ptr<Model>> models;
    std::vector<std::unique_ptr<DrawableObject>> objects;
    glm::vec3 backgroundColor = glm::vec3(0.0f);
    std::vector<std::unique_ptr<Light>> lights;
    Light* flashlight = nullptr;

    std::shared_ptr<CubeMap> skyboxMap;
    ShaderProgram* skyboxShader = nullptr;
    Model* skyboxModel = nullptr;

    Model* insertModel = nullptr;
    ShaderProgram* insertShader = nullptr;

    Model* movingModel = nullptr;
    ShaderProgram* movingShader = nullptr;
    std::shared_ptr<Texture> movingTexture;

    int nextID = 1;

    struct ControlPoint
    {
        DrawableObject* object;
        std::shared_ptr<BezierMove> curve;
        int index;
    };
    std::vector<ControlPoint> controlPoints;
    int selectedPoint = -1;
};
