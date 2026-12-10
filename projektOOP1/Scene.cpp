/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "Scene.h"

#include "Shader.h"
#include "Transformation.h"
#include "Translate.h"
#include "Scale.h"
#include "LineMove.h"

ShaderProgram* Scene::addShaderProgram(const std::string& vertexPath, const std::string& fragmentPath, bool useCamera)
{
    Shader vertexShader(GL_VERTEX_SHADER, vertexPath);
    Shader fragmentShader(GL_FRAGMENT_SHADER, fragmentPath);
    shaderPrograms.push_back(std::make_unique<ShaderProgram>(vertexShader, fragmentShader));

    ShaderProgram* shaderProgram = shaderPrograms.back().get();
    if (useCamera)
        shaderProgram->setCamera(&camera);
    return shaderProgram;
}

Model* Scene::addModel(const float* vertices, GLsizei vertexCount, VertexFormat format)
{
    models.push_back(std::make_unique<Model>(vertices, vertexCount, format));
    return models.back().get();
}

Model* Scene::addModel(const ModelData& data)
{
    return addModel(data.vertices, data.vertexCount, data.format);
}

DrawableObject* Scene::addObject(Model* model, ShaderProgram* shaderProgram)
{
    objects.push_back(std::make_unique<DrawableObject>(model, shaderProgram));
    objects.back()->setID(nextID++);
    return objects.back().get();
}

void Scene::setSkybox(std::shared_ptr<CubeMap> cubeMap)
{
    skyboxMap = cubeMap;
    skyboxShader = addShaderProgram("shaders/skybox.vert", "shaders/skybox.frag");
    skyboxModel = addModel(Models::skybox);
}

void Scene::render()
{
    glEnable(GL_STENCIL_TEST);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

    if (skyboxMap)
    {
        glStencilFunc(GL_ALWAYS, 0, 0xFF);
        glDepthMask(GL_FALSE); // vyplne se hloubka -> depth 1 protože se před renderem sceny nastaví na 1
        skyboxShader->use();
        skyboxMap->bind(0);
        skyboxShader->setUniform("skyboxUnit", 0);
        skyboxModel->draw();
        glDepthMask(GL_TRUE); //zapne se pro další objekty
    }

    for (const auto& object : objects)
    {
        glStencilFunc(GL_ALWAYS, object->getID(), 0xFF);
        object->draw();
    }

    glUseProgram(0);
}

void Scene::update(float time)
{
    for (const auto& object : objects)
    {
        object->update(time);
    }

    for (const auto& light : lights)
        light->update(time);

    if (flashlight)
    {
        flashlight->setPosition(camera.getPosition());
        flashlight->setDirection(camera.getTarget());
    }

    if (!lights.empty())
    {
        for (auto& shaderProgram : shaderPrograms)
        {
            shaderProgram->use();
            for (size_t i = 0; i < lights.size(); i++)
                lights[i]->apply(*shaderProgram, (int)i);
            shaderProgram->setUniform("numberOfLights", (int)lights.size());
        }
        glUseProgram(0);
    }
}

Light* Scene::addLight(std::unique_ptr<Light> newLight)
{
    lights.push_back(std::move(newLight));
    return lights.back().get();
}

void Scene::setFlashlight(Light* newFlashlight)
{
    flashlight = newFlashlight;
}

void Scene::toggleFlashlight()
{
    if (!flashlight)
        return;
    flashlight->setEnabled(!flashlight->isEnabled());
    printf("Flashlight: %s\n", flashlight->isEnabled() ? "on" : "off");
}

Camera* Scene::getCamera()
{
    return &camera;
}

void Scene::setBackgroundColor(const glm::vec3& color)
{
    backgroundColor = color;
}

glm::vec3 Scene::getBackgroundColor() const
{
    return backgroundColor;
}

void Scene::setUniformForAll(const std::string& name, int value)
{
    for (auto& shaderProgram : shaderPrograms)
    {
        shaderProgram->use();
        shaderProgram->setUniform(name, value);
    }
    glUseProgram(0);
}

void Scene::setInsertObject(Model* model, ShaderProgram* shaderProgram)
{
    insertModel = model;
    insertShader = shaderProgram;
}

void Scene::insertObject(const glm::vec3& position)
{
    if (!insertModel)
        return;

    auto t = std::make_shared<Transformation>();
    t->add(std::make_shared<Translate>(position));
    t->add(std::make_shared<Scale>(glm::vec3(0.7f)));

    DrawableObject* object = addObject(insertModel, insertShader);
    object->setTransformation(t);
    printf("Inserted object %d at [%f,%f,%f]\n", object->getID(), position.x, position.y, position.z);
}

void Scene::setMovingObject(Model* model, ShaderProgram* shaderProgram, std::shared_ptr<Texture> texture)
{
    movingModel = model;
    movingShader = shaderProgram;
    movingTexture = texture;
}

void Scene::addMovingObject(const glm::vec3& a, const glm::vec3& b)
{
    if (!movingModel)
        return;

    auto t = std::make_shared<Transformation>();
    t->add(std::make_shared<LineMove>(a, b, 0.25f));

    DrawableObject* object = addObject(movingModel, movingShader);
    object->setTransformation(t);
    if (movingTexture)
        object->setTexture(movingTexture);
    printf("Moving object %d from [%f,%f,%f] to [%f,%f,%f]\n", object->getID(), a.x, a.y, a.z, b.x, b.y, b.z);
}

void Scene::selectObject(int id)
{
    for (size_t i = 0; i < objects.size(); i++)
    {
        if (objects[i]->getID() == id)
        {
            printf("Selected object %d\n", id);
            if (objects[i]->isRemovable())
            {
                if (objects[i]->getLight())
                {
                    objects[i]->getLight()->setEnabled(false);
                    printf("Firefly caught!\n");
                }
                objects.erase(objects.begin() + i);
                printf("Object %d removed\n", id);
            }
            return;
        }
    }
    printf("Nothing selected\n");
}

void Scene::addControlPoint(DrawableObject* object, std::shared_ptr<BezierMove> curve, int index)
{
    controlPoints.push_back({ object, curve, index });
}

bool Scene::selectControlPoint(int id)
{
    for (size_t i = 0; i < controlPoints.size(); i++)
    {
        if (controlPoints[i].object->getID() == id)
        {
            selectedPoint = (int)i;
            printf("Control point %d selected, click new position\n", controlPoints[i].index);
            return true;
        }
    }
    printf("No control point selected\n");
    return false;
}

void Scene::moveControlPoint(const glm::vec3& position)
{
    if (selectedPoint < 0)
        return;
    ControlPoint& point = controlPoints[selectedPoint];
    point.curve->setPoint(point.index, position);
    if (point.index == 0) // closed curve: last point = first point
        point.curve->setPoint(point.curve->getPointCount() - 1, position);

    auto t = std::make_shared<Transformation>();
    t->add(std::make_shared<Translate>(position));
    t->add(std::make_shared<Scale>(glm::vec3(0.2f)));
    point.object->setTransformation(t);
    selectedPoint = -1;
}
