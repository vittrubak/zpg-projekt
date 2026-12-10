/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "Application.h"

#include "Transformation.h"
#include "Translate.h"
#include "Rotate.h"
#include "Scale.h"
#include "DynamicRotate.h"
#include "RandomMove.h"
#include "BezierMove.h"

#include <cstdio>
#include <cstdlib>
#include <memory>
#include <vector>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <ctime>
#include <cmath>
#include <glm/geometric.hpp>


static float randomFloat(float min, float max)
{
    return min + (max - min) * (rand() / (float)RAND_MAX);
}

Application::Application()
    : window(nullptr),
    rotateVal(50.f), rotateRight(false)
{
}

Application::~Application()
{
    scenes.clear(); // before glfwTerminate

    if (window)
    {
        glfwDestroyWindow(window);
        glfwTerminate();
    }
}

void Application::initialization()
{
    glfwSetErrorCallback(errorCallback);

    if (!glfwInit())
        exit(EXIT_FAILURE);

    window = glfwCreateWindow(800, 600, "ZPG", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    glfwSetWindowUserPointer(window, this);

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
    {
        printf("GLAD initialization failed\n");
        exit(EXIT_FAILURE);
    }

    printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
    printf("Vendor %s\n", glGetString(GL_VENDOR));
    printf("Renderer %s\n", glGetString(GL_RENDERER));
    printf("GLSL %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
    int textureUnits;
    glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &textureUnits);
    printf("Texture units: %d\n", textureUnits);
    int major, minor, revision;
    glfwGetVersion(&major, &minor, &revision);
    printf("Using GLFW %i.%i.%i\n", major, minor, revision);

    glfwSetKeyCallback(window, keyCallback);
    glfwSetCursorPosCallback(window, cursorCallback);
    glfwSetMouseButtonCallback(window, buttonCallback);
    glfwSetWindowFocusCallback(window, windowFocusCallback);
    glfwSetWindowIconifyCallback(window, windowIconifyCallback);
    glfwSetWindowSizeCallback(window, windowSizeCallback);

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
}

void Application::createScenes()
{
    // 1: triangle
    {
        float points[] = {
        0.0f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
        0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
       -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f
        };

        auto scene = std::make_unique<Scene>();
        ShaderProgram* shader = scene->addShaderProgram("shaders/matrix.vert", "shaders/basic1.frag");
        Model* triangle = scene->addModel(points, 3, VertexFormat::PositionNormal);

        DrawableObject* triangleObject = scene->addObject(triangle, shader);

        auto T = std::make_shared<Transformation>();
        T->add(std::make_shared<Rotate>(70.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
        T->add(std::make_shared<Translate>(glm::vec3(0.5f,-0.2f,0.0f)));
        T->add(std::make_shared<Scale>(glm::vec3(0.6f)));
        triangleObject->setTransformation(T);
        addSignature(scene.get());
        scenes.push_back(std::move(scene));
    }

    // 2: sphere
    {
        auto scene = std::make_unique<Scene>();
        ShaderProgram* shader = scene->addShaderProgram("shaders/matrix.vert", "shaders/basic1.frag");
        Model* ball = scene->addModel(Models::sphere);
        scene->addObject(ball, shader);

        addSignature(scene.get());
        scenes.push_back(std::move(scene));
    }

    // 3: forest
    {
        auto scene = std::make_unique<Scene>();
        scene->setBackgroundColor(glm::vec3(0.53f, 0.81f, 0.92f));
        ShaderProgram* treeShader = scene->addShaderProgram("shaders/tree.vert", "shaders/shade.frag");
        ShaderProgram* bushShader = scene->addShaderProgram("shaders/bush.vert", "shaders/shade.frag");
        ShaderProgram* groundShader = scene->addShaderProgram("shaders/matrix.vert", "shaders/color.frag");
        //ShaderProgram* blinnShader = scene->addShaderProgram("shaders/treeLighting.vert", "shaders/blinn.frag");

        //blinnShader->use();
        //blinnShader->setUniform("lightPosition", glm::vec3(0.0f, 6.0f, 0.0f));
        //glUseProgram(0);

        static const float plane[] = {
             1.0f, 0.0f,  1.0f, 0.0f, 1.0f, 0.0f,
             1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, 0.0f,  1.0f, 0.0f, 1.0f, 0.0f,
             1.0f, 0.0f,  1.0f, 0.0f, 1.0f, 0.0f
        };
        Model* groundModel = scene->addModel(plane, 6, VertexFormat::PositionNormal);
        Model* treeModel = scene->addModel(Models::tree);
        Model* bushModel = scene->addModel(Models::bushes);

        groundShader->use();
        groundShader->setUniform("objectColor", glm::vec3(0.3f, 0.5f, 0.2f));
        glUseProgram(0);

        auto groundT = std::make_shared<Transformation>();
        groundT->add(std::make_shared<Scale>(glm::vec3(60.0f, 1.0f, 60.0f)));
        DrawableObject* ground = scene->addObject(groundModel, groundShader);
        ground->setRemovable(false);
        ground->setTransformation(groundT);

        srand((unsigned)time(nullptr));

        const int treeCount = 74; // at least 74
        const int bushCount = 80;
        const float forestSize = 60.0f;

        const glm::vec3 clockPositions[] = { glm::vec3(-2.5f, 1.6f, 36.0f), glm::vec3(6.0f, 1.6f, 15.0f) };
        const float clockYaw[] = { 0.0f, -15.0f };

        for (int i = 0; i < treeCount; i++)
        {
            auto t = std::make_shared<Transformation>();
            t->add(std::make_shared<Translate>(glm::vec3(randomFloat(-forestSize, forestSize), 0.0f, randomFloat(-forestSize, forestSize))));
            t->add(std::make_shared<Rotate>(randomFloat(0.0f, 360.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
            t->add(std::make_shared<Scale>(glm::vec3(randomFloat(0.5f, 0.9f))));

            DrawableObject* tree = scene->addObject(treeModel, treeShader);
            tree->setTransformation(t);
        }

        for (int i = 0; i < bushCount; i++)
        {
            auto t = std::make_shared<Transformation>();
            t->add(std::make_shared<Translate>(glm::vec3(randomFloat(-forestSize, forestSize), 0.0f, randomFloat(-forestSize, forestSize))));
            t->add(std::make_shared<Rotate>(randomFloat(0.0f, 360.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
            t->add(std::make_shared<Scale>(glm::vec3(randomFloat(1.5f, 4.0f))));

            DrawableObject* bush = scene->addObject(bushModel, bushShader);
            bush->setTransformation(t);
        }

        ShaderProgram* clockShader = scene->addShaderProgram("shaders/clock.vert", "shaders/basic.frag");
        clockShaders.push_back(clockShader);
        Model* clockModel = scene->addModel(Models::clock);

        for (int i = 0; i < 2; i++)
        {
            auto t = std::make_shared<Transformation>();
            t->add(std::make_shared<Translate>(clockPositions[i]));
            t->add(std::make_shared<Rotate>(clockYaw[i], glm::vec3(0.0f, 1.0f, 0.0f)));
            t->add(std::make_shared<Rotate>(180.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
            t->add(std::make_shared<Scale>(glm::vec3(-1.0f, 1.0f, 1.0f))); // model is mirrored
            t->add(std::make_shared<Scale>(glm::vec3(1.2f)));

            DrawableObject* clock = scene->addObject(clockModel, clockShader);
            clock->setTransformation(t);
        }

        scene->getCamera()->setPosition(glm::vec3(0.0f, 1.7f, forestSize + 10.0f));

        addSignature(scene.get());
        scenes.push_back(std::move(scene));
    }

    // 4: clock
    {
        auto scene = std::make_unique<Scene>();
        scene->setBackgroundColor(glm::vec3(0.53f, 0.81f, 0.92f));
        ShaderProgram* clockShader = scene->addShaderProgram("shaders/clock.vert", "shaders/basic.frag");
        clockShaders.push_back(clockShader);

        Model* clockModel = scene->addModel(Models::clock);

        auto t = std::make_shared<Transformation>();
        t->add(std::make_shared<Rotate>(180.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
        t->add(std::make_shared<Scale>(glm::vec3(-1.0f, 1.0f, 1.0f)));
        DrawableObject* clock = scene->addObject(clockModel, clockShader);
        clock->setTransformation(t);

        addSignature(scene.get());
        scenes.push_back(std::move(scene));
    }

    // 5: solar system
    {
        auto scene = std::make_unique<Scene>();
        ShaderProgram* shader = scene->addShaderProgram("shaders/matrix.vert", "shaders/basic.frag");
        ShaderProgram* ambientShader = scene->addShaderProgram("shaders/lighting.vert", "shaders/ambient.frag");
        ShaderProgram* lambertShader = scene->addShaderProgram("shaders/lighting.vert", "shaders/lambert.frag");
        ShaderProgram* phongShader = scene->addShaderProgram("shaders/lighting.vert", "shaders/phong.frag");
        ShaderProgram* blinnShader = scene->addShaderProgram("shaders/lighting.vert", "shaders/blinn.frag");

        Model* sunModel = scene->addModel(Models::sun);
        Model* earthModel = scene->addModel(Models::earth);
        Model* moonModel = scene->addModel(Models::moon);

        
        auto tilt = std::make_shared<Rotate>(15.0f, glm::vec3(1.0f, 0.0f, 0.0f));

        
        auto sunT = std::make_shared<Transformation>();
        sunT->add(tilt);
        sunT->add(std::make_shared<Scale>(glm::vec3(0.2f)));

        DrawableObject* sun = scene->addObject(sunModel, ambientShader);
        sun->setTransformation(sunT);

       
        auto earthOrbit = std::make_shared<Transformation>();
        earthOrbit->add(tilt);
        earthOrbit->add(std::make_shared<DynamicRotate>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f), 20.0f));
        earthOrbit->add(std::make_shared<Translate>(glm::vec3(0.6f, 0.0f, 0.0f)));


        auto earthT = std::make_shared<Transformation>();
        earthT->add(earthOrbit);
        earthT->add(std::make_shared<DynamicRotate>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f), 90.0f));
        earthT->add(std::make_shared<Scale>(glm::vec3(0.08f)));

        DrawableObject* earth = scene->addObject(earthModel, blinnShader);
        earth->setTransformation(earthT);

        auto moonT = std::make_shared<Transformation>();
        moonT->add(earthOrbit);
        moonT->add(std::make_shared<DynamicRotate>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f), 120.0f));
        moonT->add(std::make_shared<Translate>(glm::vec3(0.15f, 0.0f, 0.0f)));
        moonT->add(std::make_shared<Scale>(glm::vec3(0.025f)));
        
        DrawableObject* moon = scene->addObject(moonModel, blinnShader);
        moon->setTransformation(moonT);

        Model* rocketModel = scene->addModel(Models::rocket);

        auto rocketT = std::make_shared<Transformation>();
        rocketT->add(tilt);
        rocketT->add(std::make_shared<DynamicRotate>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f), -30.0f));
        rocketT->add(std::make_shared<Translate>(glm::vec3(1.0f, 0.0f, 0.0f)));                   
        rocketT->add(std::make_shared<Rotate>(90.0f, glm::vec3(1.0f, 0.0f, 0.0f)));               
        rocketT->add(std::make_shared<Scale>(glm::vec3(0.01f)));                     

        DrawableObject* rocketObj = scene->addObject(rocketModel, blinnShader);
        rocketObj->setTransformation(rocketT);

        addSignature(scene.get());
        scenes.push_back(std::move(scene));
    }

    {
        auto scene = std::make_unique<Scene>();
        ShaderProgram* ambientShader = scene->addShaderProgram("shaders/lighting.vert", "shaders/ambient.frag");
        ShaderProgram* lambertShader = scene->addShaderProgram("shaders/lighting.vert", "shaders/lambert.frag");
        ShaderProgram* phongShader = scene->addShaderProgram("shaders/lighting.vert", "shaders/phong.frag");
        ShaderProgram* blinnShader = scene->addShaderProgram("shaders/lighting.vert", "shaders/blinn.frag");

        Model* sphereModel = scene->addModel(Models::sphere);

        const glm::vec3 positions[] = {
            glm::vec3(2.0f, 0.0f, 0.0f), glm::vec3(-2.0f, 0.0f, 0.0f),
            glm::vec3(0.0f, 0.0f, 2.0f), glm::vec3(0.0f, 0.0f, -2.0f)
        };

        auto t1 = std::make_shared<Transformation>();
        t1->add(std::make_shared<Translate>(positions[0]));
        DrawableObject* sphere1 = scene->addObject(sphereModel, ambientShader);
        sphere1->setTransformation(t1);

        auto t2 = std::make_shared<Transformation>();
        t2->add(std::make_shared<Translate>(positions[1]));
        DrawableObject* sphere2 = scene->addObject(sphereModel, lambertShader);
        sphere2->setTransformation(t2);

        auto t3 = std::make_shared<Transformation>();
        t3->add(std::make_shared<Translate>(positions[2]));
        DrawableObject* sphere3 = scene->addObject(sphereModel, phongShader);
        sphere3->setTransformation(t3);

        auto t4 = std::make_shared<Transformation>();
        t4->add(std::make_shared<Translate>(positions[3]));
        DrawableObject* sphere4 = scene->addObject(sphereModel, blinnShader);
        sphere4->setTransformation(t4);

        scene->getCamera()->setPosition(glm::vec3(0.0f, 8.0f, 0.0f));
        scene->getCamera()->rotate(0.0f, glm::radians(90.0f));

        addSignature(scene.get());
        scenes.push_back(std::move(scene));
    }

    // 7: normal test
    {
        auto scene = std::make_unique<Scene>();
        ShaderProgram* phongShader = scene->addShaderProgram("shaders/lighting.vert", "shaders/phong.frag");
        phongShader->use();
        phongShader->setUniform("objectColor", glm::vec3(0.4f, 0.6f, 0.9f));
        phongShader->setUniform("lightPosition", glm::vec3(3.0f, 3.0f, 3.0f));
        glUseProgram(0);

        Model* sphereModel = scene->addModel(Models::sphere);

        auto t = std::make_shared<Transformation>();
        t->add(std::make_shared<Translate>(glm::vec3(0.0f, 0.0f, -4.0f)));
        t->add(std::make_shared<Rotate>(45.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
        t->add(std::make_shared<Scale>(glm::vec3(2.0f, 0.6f, 1.0f)));
        DrawableObject* sphere = scene->addObject(sphereModel, phongShader);
        sphere->setTransformation(t);

        addSignature(scene.get());
        scenes.push_back(std::move(scene));
    }

    // 8: sphere backside
    {
        auto scene = std::make_unique<Scene>();
        ShaderProgram* phongShader = scene->addShaderProgram("shaders/lighting.vert", "shaders/phong.frag");
        phongShader->use();
        phongShader->setUniform("objectColor", glm::vec3(0.4f, 0.6f, 0.9f));
        phongShader->setUniform("lightPosition", glm::vec3(0.0f, 0.0f, -10.0f));
        phongShader->setUniform("shininess", 1.0f);
        glUseProgram(0);

        Model* sphereModel = scene->addModel(Models::sphere);

        auto t = std::make_shared<Transformation>();
        t->add(std::make_shared<Translate>(glm::vec3(0.0f, 0.0f, -3.0f)));
        DrawableObject* sphere = scene->addObject(sphereModel, phongShader);
        sphere->setTransformation(t);

        addSignature(scene.get());
        scenes.push_back(std::move(scene));
    }

    // 9: night forest with more lights
    {
        auto scene = std::make_unique<Scene>();
        scene->setBackgroundColor(glm::vec3(0.01f, 0.01f, 0.03f));
        ShaderProgram* treeShader = scene->addShaderProgram("shaders/treeLighting.vert", "shaders/lights.frag");
        ShaderProgram* litShader = scene->addShaderProgram("shaders/lighting.vert", "shaders/lights.frag");
        ShaderProgram* fireflyShader = scene->addShaderProgram("shaders/lighting.vert", "shaders/ambient.frag");

        const glm::vec3 fireflyColor(1.0f, 0.9f, 0.4f);

        static const float plane[] = {
             1.0f, 0.0f,  1.0f, 0.0f, 1.0f, 0.0f,
             1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, 0.0f,  1.0f, 0.0f, 1.0f, 0.0f,
             1.0f, 0.0f,  1.0f, 0.0f, 1.0f, 0.0f
        };
        Model* groundModel = scene->addModel(plane, 6, VertexFormat::PositionNormal);
        Model* treeModel = scene->addModel(Models::tree);
        Model* bushModel = scene->addModel(Models::bushes);
        Model* sphereModel = scene->addModel(Models::sphere);

        auto groundMaterial = std::make_shared<Material>(glm::vec3(0.25f, 0.4f, 0.15f), 8.0f, 0.03f);
        auto bushMaterial = std::make_shared<Material>(glm::vec3(0.2f, 0.5f, 0.15f), 8.0f, 0.03f);
        auto treeMaterial = std::make_shared<Material>(glm::vec3(1.0f), 16.0f, 0.03f);
        auto fireflyMaterial = std::make_shared<Material>(fireflyColor);

        auto groundT = std::make_shared<Transformation>();
        groundT->add(std::make_shared<Scale>(glm::vec3(60.0f, 1.0f, 60.0f)));
        DrawableObject* ground = scene->addObject(groundModel, litShader);
        ground->setTransformation(groundT);
        ground->setMaterial(groundMaterial);

        const float forestSize = 30.0f;
        for (int i = 0; i < 74; i++)
        {
            auto t = std::make_shared<Transformation>();
            t->add(std::make_shared<Translate>(glm::vec3(randomFloat(-forestSize, forestSize), 0.0f, randomFloat(-forestSize, forestSize))));
            t->add(std::make_shared<Rotate>(randomFloat(0.0f, 360.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
            t->add(std::make_shared<Scale>(glm::vec3(randomFloat(0.5f, 0.9f))));
            DrawableObject* tree = scene->addObject(treeModel, treeShader);
            tree->setTransformation(t);
            tree->setMaterial(treeMaterial);
        }
        for (int i = 0; i < 80; i++)
        {
            auto t = std::make_shared<Transformation>();
            t->add(std::make_shared<Translate>(glm::vec3(randomFloat(-forestSize, forestSize), 0.0f, randomFloat(-forestSize, forestSize))));
            t->add(std::make_shared<Rotate>(randomFloat(0.0f, 360.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
            t->add(std::make_shared<Scale>(glm::vec3(randomFloat(1.5f, 4.0f))));
            DrawableObject* bush = scene->addObject(bushModel, litShader);
            bush->setTransformation(t);
            bush->setMaterial(bushMaterial);
        }

        ground->setRemovable(false);

        auto moon = std::make_unique<Light>(LightType::Directional, glm::vec3(0.10f, 0.12f, 0.25f));
        moon->setDirection(glm::vec3(-0.4f, -1.0f, -0.3f));
        scene->addLight(std::move(moon));

        const glm::vec3 lampPosition(3.0f, 4.0f, forestSize - 3.0f);
        auto lamp = std::make_unique<Light>(LightType::Spot, glm::vec3(1.0f, 0.75f, 0.4f));
        lamp->setPosition(lampPosition);
        lamp->setDirection(glm::vec3(0.0f, -1.0f, 0.0f));
        lamp->setAttenuation(glm::vec3(1.0f, 0.05f, 0.01f));
        lamp->setCone(30.0f, 45.0f);
        Light* bultL = scene->addLight(std::move(lamp));
        //scene->addLight(std::move(lamp));

        auto poleT = std::make_shared<Transformation>();
        poleT->add(std::make_shared<Translate>(lampPosition - glm::vec3(0.0f, 2.0f, 0.0f)));
        poleT->add(std::make_shared<Scale>(glm::vec3(0.06f, 2.0f, 0.06f)));
        DrawableObject* pole = scene->addObject(sphereModel, litShader);
        pole->setTransformation(poleT);
        pole->setMaterial(std::make_shared<Material>(glm::vec3(0.3f), 32.0f, 0.03f));

        auto bulbT = std::make_shared<Transformation>();
        bulbT->add(std::make_shared<Translate>(lampPosition));
        bulbT->add(std::make_shared<Scale>(glm::vec3(0.2f)));
        DrawableObject* bulb = scene->addObject(sphereModel, fireflyShader);
        bulb->setTransformation(bulbT);
        bulb->setMaterial(std::make_shared<Material>(glm::vec3(1.0f, 0.85f, 0.6f)));
        bulb->setLight(bultL);

        for (int i = 0; i < 5; i++)
        {
            glm::vec3 center(randomFloat(-6.0f, 6.0f), 1.2f, randomFloat(forestSize - 12.0f, forestSize - 2.0f));
            auto path = std::make_shared<RandomMove>(center, 2.0f, 1.0f);

            auto light = std::make_unique<Light>(LightType::Point, 1.5f * fireflyColor);
            light->setAttenuation(glm::vec3(1.0f, 0.35f, 0.44f));
            light->setTransformation(path);
            Light* fireflyLight = scene->addLight(std::move(light));

            auto fireflyT = std::make_shared<Transformation>();
            fireflyT->add(path);
            fireflyT->add(std::make_shared<Scale>(glm::vec3(0.08f)));
            DrawableObject* firefly = scene->addObject(sphereModel, fireflyShader);
            firefly->setTransformation(fireflyT);
            firefly->setMaterial(fireflyMaterial);
            firefly->setLight(fireflyLight);
        }

        auto flashlight = std::make_unique<Light>(LightType::Spot, glm::vec3(1.0f, 1.0f, 0.9f));
        flashlight->setAttenuation(glm::vec3(1.0f, 0.09f, 0.032f));
        flashlight->setCone(13.0f, 18.0f);
        flashlight->setEnabled(false);
        scene->setFlashlight(scene->addLight(std::move(flashlight)));

        scene->getCamera()->setPosition(glm::vec3(0.0f, 1.7f, forestSize + 5.0f));

        addSignature(scene.get());
        scenes.push_back(std::move(scene));
    }

    // 10: textured plane
    {
        auto scene = std::make_unique<Scene>();
        ShaderProgram* textureShader = scene->addShaderProgram("shaders/texture.vert", "shaders/texture.frag");
        Model* plainModel = scene->addModel(Models::plain);
        auto fence = std::make_shared<Texture>("texture/wooden_fence.png");

        auto t = std::make_shared<Transformation>();
        t->add(std::make_shared<Scale>(glm::vec3(0.5f)));
        t->add(std::make_shared<DynamicRotate>(0.0f, glm::vec3(1.0f, 1.0f, 0.0f), 57.3f));
        DrawableObject* plane = scene->addObject(plainModel, textureShader);
        plane->setTransformation(t);
        plane->setTexture(fence);

        addSignature(scene.get());
        scenes.push_back(std::move(scene));
    }

    // 11: two textures
    {
        auto scene = std::make_unique<Scene>();
        ShaderProgram* multiShader = scene->addShaderProgram("shaders/texture.vert", "shaders/multitexture.frag");
        Model* plainModel = scene->addModel(Models::plain);

        auto fence = std::make_shared<Texture>("texture/wooden_fence.png");
        auto second = std::make_shared<Texture>("texture/toiled.jpg");

        auto t = std::make_shared<Transformation>();
        t->add(std::make_shared<Rotate>(45.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
        DrawableObject* plane = scene->addObject(plainModel, multiShader);
        plane->setTransformation(t);
        plane->addTexture(fence);
        plane->addTexture(second);

        addSignature(scene.get());
        scenes.push_back(std::move(scene));
    }
        //shrek
    {
        auto scene = std::make_unique<Scene>();
        ShaderProgram* textureShader = scene->addShaderProgram("shaders/texture.vert", "shaders/texture.frag");
        Model* shrekModel = scene->addModel(Models::shrek);

        auto shrekTex = std::make_shared<Texture>("texture/shrek.png");
        auto t = std::make_shared<Transformation>();
        t->add(std::make_shared<Translate>(glm::vec3(-1.3f, -0.9f, 0.0f)));
        t->add(std::make_shared<DynamicRotate>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f), 30.0f));

        DrawableObject* shrek = scene->addObject(shrekModel, textureShader);
        shrek->setTransformation(t);
        shrek->setTexture(shrekTex);

        auto fionaT = std::make_shared<Transformation>();
        fionaT->add(std::make_shared<Translate>(glm::vec3(1.3f, -0.9f, 0.0f)));
        fionaT->add(std::make_shared<DynamicRotate>(0.0f, glm::vec3(0.0f, 1.0f, 0.0f), -30.0f));
        DrawableObject* fiona = scene->addObject(scene->addModel(Models::fiona), textureShader);
        fiona->setTransformation(fionaT);
        fiona->setTexture(std::make_shared<Texture>("texture/fiona.png"));

        auto terrainT = std::make_shared<Transformation>();
        terrainT->add(std::make_shared<Translate>(glm::vec3(0.0f, -0.9f, 0.0f)));
        terrainT->add(std::make_shared<Scale>(glm::vec3(0.2f)));
        DrawableObject* terrain = scene->addObject(scene->addModel(Models::teren), textureShader);
        terrain->setTransformation(terrainT);
        terrain->setTexture(std::make_shared<Texture>("texture/grass.png"));
        terrain->setRemovable(false);

        ShaderProgram* treeShader = scene->addShaderProgram("shaders/treeLighting.vert", "shaders/blinn.frag");
        treeShader->use();
        treeShader->setUniform("lightPosition", glm::vec3(0.0f, 10.0f, 0.0f));
        glUseProgram(0);

        Model* treeModel = scene->addModel(Models::tree);
        const glm::vec3 treePositions[] = { glm::vec3(-5.0f, -0.9f, -4.0f), glm::vec3(4.0f, -0.9f, -6.0f), glm::vec3(-2.0f, -0.9f, -9.0f), glm::vec3(6.0f, -0.9f, -2.0f) };
        for (int i = 0; i < 4; i++)
        {
            auto t = std::make_shared<Transformation>();
            t->add(std::make_shared<Translate>(treePositions[i]));
            t->add(std::make_shared<Scale>(glm::vec3(0.7f)));
            DrawableObject* tree = scene->addObject(treeModel, treeShader);
            tree->setTransformation(t);
        }

        scene->setInsertObject(treeModel, treeShader);
        scene->setMovingObject(shrekModel, textureShader, shrekTex);

        scene->setSkybox(std::make_shared<CubeMap>("texture/cubemap"));
        scene->getCamera()->setPosition(glm::vec3(0.0f, 0.5f, 8.0f));

        addSignature(scene.get());

        scenes.push_back(std::move(scene));

    }
        //door
    {
        auto scene = std::make_unique<Scene>();
        ShaderProgram* textureShader = scene->addShaderProgram("shaders/texture.vert", "shaders/texture.frag");
        Model* doorModel = scene->addModel(Models::door);

        auto doorTex = std::make_shared<Texture>("texture/door.png");
        auto t = std::make_shared<Transformation>();
        t->add(std::make_shared<Translate>(glm::vec3(0.0f, -1.5f, 0.0f)));
        t->add(std::make_shared<Rotate>(90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));

        DrawableObject* door = scene->addObject(doorModel, textureShader);
        door->setTransformation(t);
        door->setTexture(doorTex);

        addSignature(scene.get());

        scenes.push_back(std::move(scene));
    }


    // 14: EB408
    {
        auto scene = std::make_unique<Scene>();
        scene->setBackgroundColor(glm::vec3(0.53f, 0.81f, 0.92f));
        ShaderProgram* textureShader = scene->addShaderProgram("shaders/texture.vert", "shaders/texture.frag");

        DrawableObject* room = scene->addObject(scene->addModel(Models::eb408), textureShader);
        room->setTexture(std::make_shared<Texture>("texture/eb408.png"));

        const glm::vec3 yAxis(0.0f, 1.0f, 0.0f);
        const float boardWallX = -3.82f;

        auto doorT = std::make_shared<Transformation>();
        doorT->add(std::make_shared<Translate>(glm::vec3(-2.4f, 0.0f, 7.8f)));
        DrawableObject* door = scene->addObject(scene->addModel(Models::door), textureShader);
        door->setTransformation(doorT);
        door->setTexture(std::make_shared<Texture>("texture/door.png"));

        auto boardT = std::make_shared<Transformation>();
        boardT->add(std::make_shared<Translate>(glm::vec3(boardWallX, 0.0f, 3.7f)));
        DrawableObject* board = scene->addObject(scene->addModel(Models::whiteboard), textureShader);
        board->setTransformation(boardT);
        board->setTexture(std::make_shared<Texture>("texture/whiteboard_phong.png"));

        Model* tableModel = scene->addModel(Models::table);
        Model* chairModel = scene->addModel(Models::orangeChair);
        auto tableTexture = std::make_shared<Texture>("texture/table.png");
        auto chairTexture = std::make_shared<Texture>("texture/orange_chair.png");

        const float rowsX[] = { -0.8f, 1.0f, 2.8f };
        const float columnsZ[] = { 1.7f, 5.3f };
        for (float x : rowsX)
        {
            for (float z : columnsZ)
            {
                auto tableT = std::make_shared<Transformation>();
                tableT->add(std::make_shared<Translate>(glm::vec3(x, 0.0f, z)));
                tableT->add(std::make_shared<Rotate>(90.0f, yAxis));
                DrawableObject* table = scene->addObject(tableModel, textureShader);
                table->setTransformation(tableT);
                table->setTexture(tableTexture);

                for (float offset : { -0.45f, 0.45f })
                {
                    auto chairT = std::make_shared<Transformation>();
                    chairT->add(std::make_shared<Translate>(glm::vec3(x + 0.6f, 0.0f, z + offset)));
                    chairT->add(std::make_shared<Rotate>(-90.0f, yAxis));
                    DrawableObject* chair = scene->addObject(chairModel, textureShader);
                    chair->setTransformation(chairT);
                    chair->setTexture(chairTexture);
                }
            }
        }

        auto shrekT = std::make_shared<Transformation>();
        shrekT->add(std::make_shared<Translate>(glm::vec3(-2.8f, 0.0f, 1.5f)));
        shrekT->add(std::make_shared<Rotate>(90.0f, yAxis));
        DrawableObject* shrek = scene->addObject(scene->addModel(Models::shrek), textureShader);
        shrek->setTransformation(shrekT);
        shrek->setTexture(std::make_shared<Texture>("texture/shrek.png"));

        auto fionaT = std::make_shared<Transformation>();
        fionaT->add(std::make_shared<Translate>(glm::vec3(-2.8f, 0.0f, 5.9f)));
        fionaT->add(std::make_shared<Rotate>(90.0f, yAxis));
        DrawableObject* fiona = scene->addObject(scene->addModel(Models::fiona), textureShader);
        fiona->setTransformation(fionaT);
        fiona->setTexture(std::make_shared<Texture>("texture/fiona.png"));

        ShaderProgram* clockShader = scene->addShaderProgram("shaders/clock.vert", "shaders/basic.frag");
        clockShaders.push_back(clockShader);
        auto clockT = std::make_shared<Transformation>();
        clockT->add(std::make_shared<Translate>(glm::vec3(boardWallX + 0.07f, 2.3f, 6.3f)));
        clockT->add(std::make_shared<Rotate>(90.0f, yAxis));
        clockT->add(std::make_shared<Rotate>(180.0f, yAxis));
        clockT->add(std::make_shared<Scale>(glm::vec3(-1.0f, 1.0f, 1.0f))); // mirrored
        clockT->add(std::make_shared<Scale>(glm::vec3(0.35f)));
        scene->addObject(scene->addModel(Models::clock), clockShader)->setTransformation(clockT);

        scene->setSkybox(std::make_shared<CubeMap>("texture/cubemap"));

        scene->getCamera()->setPosition(glm::vec3(3.3f, 1.7f, 3.7f));
        scene->getCamera()->rotate(glm::radians(-90.0f), 0.0f);

        addSignature(scene.get());
        scenes.push_back(std::move(scene));
    }

    // Bezier curves
    {
        auto scene = std::make_unique<Scene>();
        scene->setBackgroundColor(glm::vec3(0.5f, 0.7f, 0.9f));
        ShaderProgram* litShader = scene->addShaderProgram("shaders/lighting.vert", "shaders/lights.frag");
        ShaderProgram* textureShader = scene->addShaderProgram("shaders/texture.vert", "shaders/texture.frag");

        static const float plane[] = {
             1.0f, 0.0f,  1.0f, 0.0f, 1.0f, 0.0f,
             1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, 0.0f,  1.0f, 0.0f, 1.0f, 0.0f,
             1.0f, 0.0f,  1.0f, 0.0f, 1.0f, 0.0f
        };
        Model* groundModel = scene->addModel(plane, 6, VertexFormat::PositionNormal);
        Model* sphereModel = scene->addModel(Models::sphere);

        auto groundT = std::make_shared<Transformation>();
        groundT->add(std::make_shared<Scale>(glm::vec3(30.0f, 1.0f, 30.0f)));
        DrawableObject* ground = scene->addObject(groundModel, litShader);
        ground->setTransformation(groundT);
        ground->setMaterial(std::make_shared<Material>(glm::vec3(0.3f, 0.6f, 0.2f)));
        ground->setRemovable(false);

        auto sun = std::make_unique<Light>(LightType::Directional, glm::vec3(1.0f));
        sun->setDirection(glm::vec3(-0.4f, -1.0f, -0.3f));
        scene->addLight(std::move(sun));

        // C1 spline
        std::vector<glm::vec3> c1Points = {
            glm::vec3(-8, 0, 0), glm::vec3(-8, 0, -6), glm::vec3(-4, 0, -8),
            glm::vec3(0, 0, -8), glm::vec3(4, 0, -8), glm::vec3(8, 0, -6),
            glm::vec3(8, 0, 0), glm::vec3(8, 0, 6), glm::vec3(-8, 0, 6),
            glm::vec3(-8, 0, 0)
        };
        // C0 spline
        std::vector<glm::vec3> c0Points = {
            glm::vec3(-6, 0, 14), glm::vec3(-4, 0, 18), glm::vec3(-2, 0, 18),
            glm::vec3(0, 0, 14), glm::vec3(2, 0, 18), glm::vec3(4, 0, 18),
            glm::vec3(6, 0, 14), glm::vec3(6, 0, 10), glm::vec3(-6, 0, 10),
            glm::vec3(-6, 0, 14)
        };

        auto shrekMove = std::make_shared<BezierMove>(c1Points, 0.25f);
        DrawableObject* shrek = scene->addObject(scene->addModel(Models::shrek), textureShader);
        shrek->setTransformation(shrekMove);
        shrek->setTexture(std::make_shared<Texture>("texture/shrek.png"));

        auto fionaMove = std::make_shared<BezierMove>(c0Points, 0.25f);
        DrawableObject* fiona = scene->addObject(scene->addModel(Models::fiona), textureShader);
        fiona->setTransformation(fionaMove);
        fiona->setTexture(std::make_shared<Texture>("texture/fiona.png"));

        auto redMaterial = std::make_shared<Material>(glm::vec3(1.0f, 0.1f, 0.1f));
        auto blueMaterial = std::make_shared<Material>(glm::vec3(0.1f, 0.2f, 1.0f));
        for (int i = 0; i < (int)c1Points.size() - 1; i++)
        {
            auto t = std::make_shared<Transformation>();
            t->add(std::make_shared<Translate>(c1Points[i]));
            t->add(std::make_shared<Scale>(glm::vec3(0.2f)));
            DrawableObject* point = scene->addObject(sphereModel, litShader);
            point->setTransformation(t);
            point->setMaterial(redMaterial);
            scene->addControlPoint(point, shrekMove, i);
        }
        for (int i = 0; i < (int)c0Points.size() - 1; i++)
        {
            auto t = std::make_shared<Transformation>();
            t->add(std::make_shared<Translate>(c0Points[i]));
            t->add(std::make_shared<Scale>(glm::vec3(0.2f)));
            DrawableObject* point = scene->addObject(sphereModel, litShader);
            point->setTransformation(t);
            point->setMaterial(blueMaterial);
            scene->addControlPoint(point, fionaMove, i);
        }

        scene->getCamera()->setPosition(glm::vec3(0.0f, 15.0f, 25.0f));
        scene->getCamera()->rotate(0.0f, glm::radians(35.0f));

        addSignature(scene.get());
        scenes.push_back(std::move(scene));
    }

    // Instancing
    {
        auto scene = std::make_unique<Scene>();
        scene->setBackgroundColor(glm::vec3(0.5f, 0.7f, 0.9f));
        ShaderProgram* litShader = scene->addShaderProgram("shaders/lighting.vert", "shaders/lights.frag");
        ShaderProgram* grassShader = scene->addShaderProgram("shaders/instanced.vert", "shaders/lights.frag");
        ShaderProgram* treeShader = scene->addShaderProgram("shaders/instancedTree.vert", "shaders/lights.frag");

        static const float plane[] = {
             1.0f, 0.0f,  1.0f, 0.0f, 1.0f, 0.0f,
             1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, 0.0f,  1.0f, 0.0f, 1.0f, 0.0f,
             1.0f, 0.0f,  1.0f, 0.0f, 1.0f, 0.0f
        };
        auto groundT = std::make_shared<Transformation>();
        groundT->add(std::make_shared<Scale>(glm::vec3(100.0f, 1.0f, 100.0f)));
        DrawableObject* ground = scene->addObject(scene->addModel(plane, 6, VertexFormat::PositionNormal), litShader);
        ground->setTransformation(groundT);
        ground->setMaterial(std::make_shared<Material>(glm::vec3(0.3f, 0.6f, 0.2f)));

        auto sun = std::make_unique<Light>(LightType::Directional, glm::vec3(1.0f));
        sun->setDirection(glm::vec3(-0.4f, -1.0f, -0.3f));
        scene->addLight(std::move(sun));

        const int grassCount = 10000;
        const int treeCount = 1000;
        std::vector<glm::mat4> grassMatrices;
        for (int i = 0; i < grassCount; i++)
        {
            glm::mat4 m = glm::translate(glm::mat4(1.0f), glm::vec3(randomFloat(-100.0f, 100.0f), 0.0f, randomFloat(-100.0f, 100.0f)));
            m = glm::rotate(m, glm::radians(randomFloat(0.0f, 360.0f)), glm::vec3(0.0f, 1.0f, 0.0f));
            m = glm::scale(m, glm::vec3(randomFloat(1.0f, 2.0f)));
            grassMatrices.push_back(m);
        }
        std::vector<glm::mat4> treeMatrices;
        for (int i = 0; i < treeCount; i++)
        {
            glm::mat4 m = glm::translate(glm::mat4(1.0f), glm::vec3(randomFloat(-100.0f, 100.0f), 0.0f, randomFloat(-100.0f, 100.0f)));
            m = glm::rotate(m, glm::radians(randomFloat(0.0f, 360.0f)), glm::vec3(0.0f, 1.0f, 0.0f));
            m = glm::scale(m, glm::vec3(randomFloat(0.5f, 0.9f)));
            treeMatrices.push_back(m);
        }

        Model* grassModel = scene->addModel(Models::bushes);
        grassModel->setInstances(grassMatrices);
        scene->addObject(grassModel, grassShader)->setMaterial(std::make_shared<Material>(glm::vec3(0.2f, 0.5f, 0.15f)));

        Model* treeModel = scene->addModel(Models::tree);
        treeModel->setInstances(treeMatrices);
        scene->addObject(treeModel, treeShader)->setMaterial(std::make_shared<Material>(glm::vec3(1.0f)));

        printf("Instancing: %d grass, %d trees, 2 draw calls\n", grassCount, treeCount);

        scene->getCamera()->setPosition(glm::vec3(0.0f, 3.0f, 100.0f));

        addSignature(scene.get());
        scenes.push_back(std::move(scene));
    }

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    setCamerasAspect(width, height);
}

void Application::setCamerasAspect(int width, int height)
{
    for (auto& scene : scenes)
        scene->getCamera()->setAspect(width, height);
}

void Application::addSignature(Scene* scene)
{
    ShaderProgram* shader = scene->addShaderProgram("shaders/matrix.vert", "shaders/signature.frag", false);
    Model* login = scene->addModel(Models::login);
    DrawableObject* signature = scene->addObject(login, shader);

    auto t = std::make_shared<Transformation>();
    t->add(std::make_shared<Translate>(glm::vec3(0.78f, -0.88f, -0.5f)));
    t->add(std::make_shared<Rotate>(-25.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
    t->add(std::make_shared<Rotate>(15.0f, glm::vec3(1.0f, 0.0f, 0.0f)));
    t->add(std::make_shared<Scale>(glm::vec3(0.17f, 0.17f, -0.3f)));
    signature->setTransformation(t);
    signature->setRemovable(false);
}
void Application::switchScene(int index)
{
    if (index < 0 || index >= (int)scenes.size())
    {
        printf("Scene %d does not exist\n", index + 1);
        return;
    }
    currentScene = index;
    printf("Switched to scene %d / %d\n", index + 1, (int)scenes.size());
}

Scene* Application::getCurrentScene()
{
    return scenes[currentScene].get();
}

void Application::run()
{
    glEnable(GL_DEPTH_TEST);

    float lastTime = (float)glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {
        float time = (float)glfwGetTime();
        float deltaTime = time - lastTime;
        lastTime = time;

        processMovement(deltaTime);
        updateClocks();

        glm::vec3 background = getCurrentScene()->getBackgroundColor();
        glClearColor(background.r, background.g, background.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
        getCurrentScene()->update(time);
        getCurrentScene()->render();

        if (clicked)
        {
            handleClick();
            clicked = false;
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void Application::processMovement(float deltaTime)
{
    const float speed = 6.0f;
    float distance = speed * deltaTime;
    Camera* camera = getCurrentScene()->getCamera();

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera->moveForward(distance);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera->moveForward(-distance);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera->moveRight(distance);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera->moveRight(-distance);
}

void Application::updateClocks()
{
    std::time_t now = std::time(nullptr);
    std::tm local;
    localtime_s(&local, &now);

    float secondDeg = local.tm_sec * 6.0f;
    float minuteDeg = local.tm_min * 6.0f + local.tm_sec * 0.1f;
    float hourDeg = (local.tm_hour % 12) * 30.0f + local.tm_min * 0.5f;

    // negative: scale(-1,1,1) reverses the direction
    for (ShaderProgram* shader : clockShaders)
    {
        shader->use();
        shader->setUniform("secondAngle", -glm::radians(secondDeg));
        shader->setUniform("minuteAngle", -glm::radians(minuteDeg));
        shader->setUniform("hourAngle", -glm::radians(hourDeg));
    }
    glUseProgram(0);
}

void Application::errorCallback(int error, const char* description)
{
    fputs(description, stderr);
}

void Application::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{  
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);
    printf("key_callback [%d,%d,%d,%d] \n", key, scancode, action, mods);

    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (app)
        app->onKey(key, scancode, action, mods);
}

void Application::onKey(int key, int scancode, int action, int mods)
{
    if (action != GLFW_PRESS)
        return;

    int sceneCount = (int)scenes.size();
    if (key == GLFW_KEY_RIGHT)
        switchScene((currentScene + 1) % sceneCount);
    else if (key == GLFW_KEY_LEFT)
        switchScene((currentScene - 1 + sceneCount) % sceneCount);
    else if (key == GLFW_KEY_N)
        setNormalMode((normalMode + 1) % 3);
    else if (key == GLFW_KEY_B)
        toggleBackfaceClip();
    else if (key == GLFW_KEY_V)        toggleResizeMode();
    else if (key == GLFW_KEY_F)
        getCurrentScene()->toggleFlashlight();
    else if (key == GLFW_KEY_K)
    {
        spotMode = (spotMode + 1) % 3;
        for (auto& scene : scenes)
            scene->setUniformForAll("spotMode", spotMode);
        const char* names[] = { "hard edge", "smooth <alpha,1>", "soft edge <alpha,beta>" };
        printf("Spot light: %s\n", names[spotMode]);
    }
    else if (key == GLFW_KEY_M)
    {
        clickMode = (clickMode + 1) % 4;
        havePointA = false;
        const char* names[] = { "insert tree", "line - moving Shrek (click A, then B)", "select (click object to remove)",
                                "move control point (click sphere, then ground)" };
        printf("Mode: %s\n", names[clickMode]);
    }
}

void Application::setNormalMode(int mode)
{
    const char* names[] = { "no transform (wrong)", "model matrix (wrong)", "normal matrix (correct)" };
    normalMode = mode;
    for (auto& scene : scenes)
        scene->setUniformForAll("normalMode", normalMode);
    printf("Normals: %s\n", names[normalMode]);
}

void Application::toggleBackfaceClip()
{
    backfaceClip = 1 - backfaceClip;
    for (auto& scene : scenes)
        scene->setUniformForAll("backfaceClip", backfaceClip);
    printf("Backface specular: %s\n", backfaceClip ? "clipped (correct)" : "not clipped (wrong)");
}

void Application::toggleResizeMode()
{
    correctResize = !correctResize;
    if (correctResize)
    {
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        setCamerasAspect(width, height);
    }
    printf("Resize: %s\n", correctResize ? "viewport + projection updated (correct)" : "only viewport, old projection (wrong)");
}

void Application::windowFocusCallback(GLFWwindow* window, int focused)
{
    printf("window_focus_callback \n");
}

void Application::windowIconifyCallback(GLFWwindow* window, int iconified)
{
    printf("window_iconify_callback \n");
}

void Application::windowSizeCallback(GLFWwindow* window, int width, int height)
{
    printf("resize %d, %d \n", width, height);
    glViewport(0, 0, width, height);

    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (app && app->correctResize)
        app->setCamerasAspect(width, height);
}

void Application::cursorCallback(GLFWwindow* window, double x, double y)
{
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (app)
        app->onCursor(x, y);
}

void Application::buttonCallback(GLFWwindow* window, int button, int action, int mode)
{
    Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (app)
        app->onButton(button, action);
}

void Application::onButton(int button, int action)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        glfwGetCursorPos(window, &clickX, &clickY);
        clicked = true;
    }

    if (button != GLFW_MOUSE_BUTTON_RIGHT)
        return;

    looking = (action == GLFW_PRESS);
    if (looking)
        glfwGetCursorPos(window, &lastX, &lastY);
}

void Application::handleClick()
{
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);

    GLint x = (GLint)clickX;
    GLint y = (GLint)clickY;
    int newy = height - y;

    GLbyte color[4];
    GLfloat depth;
    GLuint index;

    glReadPixels(x, newy, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, color);
    glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
    glReadPixels(x, newy, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);

    printf("Clicked on pixel %d, %d, color %02hhx%02hhx%02hhx%02hhx, depth %f, stencil index %u\n",
        x, y, color[0], color[1], color[2], color[3], depth, index);

    if (clickMode == 2) // mazani
    {
        getCurrentScene()->selectObject(index);
        return;
    }

    if (clickMode == 3 && !havePointA) // select ridiciho bodu bezir pak posun
    {
        havePointA = getCurrentScene()->selectControlPoint(index);
        return;
    }

    if (depth >= 1.0f) // když skybox tak to nic nenapise
        return;

    Camera* camera = getCurrentScene()->getCamera();
    glm::vec3 screenX = glm::vec3(x, newy, depth);
    glm::mat4 view = camera->getViewMatrix();
    glm::mat4 projection = camera->getProjectionMatrix();
    glm::vec4 viewPort = glm::vec4(0, 0, width, height);

    glm::vec3 pos = glm::unProject(screenX, view, projection, viewPort);
    printf("unProject [%f,%f,%f]\n", pos.x, pos.y, pos.z); // pozice zvoleneho bodu v prostoru

    if (clickMode == 0) // vlozeni objektu
    {
        getCurrentScene()->insertObject(pos); 
    }
    else if (clickMode == 1) // usecka
    {
        if (!havePointA)
        {
            pointA = pos;
            havePointA = true;
            printf("Point A set\n");
        }
        else
        {
            getCurrentScene()->addMovingObject(pointA, pos);
            havePointA = false;
        }
    }
    else if (clickMode == 3) // posun ridiciho bodu bezir
    {
        getCurrentScene()->moveControlPoint(pos);
        havePointA = false;
    }
}

void Application::onCursor(double x, double y)
{
    if (looking)
    {
        const float sensitivity = 0.005f;
        float dx = (float)(x - lastX);
        float dy = (float)(y - lastY);

        getCurrentScene()->getCamera()->rotate(dx * sensitivity, dy * sensitivity);
    }
    lastX = x;
    lastY = y;
}
