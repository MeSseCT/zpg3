#include "Application.h"
#include "LightingScene.h"
#include "SolarSystemScene.h"
#include "ForestScene.h"
#include "ClassroomScene.h"
#include "BezierScene.h"
#include "InstancingScene.h"
#include "../Models/sphere.h"
#include "../Models/tree.h"
#include "../Models/bushes.h"
#include "../Models/login.h"
#include "../Models/sun.h"
#include "../Models/earth.h"
#include "../Models/moon.h"
#include "../Models/plain.h"
#include "../Models/model.h"
#include "../chair.h"
#include "../table.h"
#include "../Models/shrek.h"
#include "../Models/fiona.h"
#include "../Models/toilet.h"
#include "../Models/clock.h"
#include "../Models/kerbal.h"
#include "../Models/starship.h"
#include "../Models/felicia.h"
#include "../Models/lamp.h"

 //Include GLFW  
#include <GLFW/glfw3.h>  

//Include GLM  
#include <glm/vec3.hpp> // glm::vec3
#include <glm/vec4.hpp> // glm::vec4
#include <glm/mat4x4.hpp> // glm::mat4
#include <glm/gtc/matrix_transform.hpp> // glm::translate, glm::rotate, glm::scale, glm::perspective
#include <glm/gtc/type_ptr.hpp> // glm::value_ptr

#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <algorithm>

static std::vector<float> prepareClock(std::vector<ModelPart>& parts)
{
    std::vector<float> vertices;
    for (int part = 0; part < 4; part++)
    {
        int firstVertex = (int)vertices.size() / 9;
        for (size_t i = 0; i < clockVertexCount; i++)
        {
            const float* vertex = clockVertices + i * 9;
            glm::vec3 color(vertex[6], vertex[7], vertex[8]);
            int clockPart = 0;
            if (color == glm::vec3(0.0f, 0.0f, 1.0f)) clockPart = 1;
            if (color == glm::vec3(0.0f, 1.0f, 0.0f)) clockPart = 2;
            if (color == glm::vec3(1.0f, 0.0f, 0.0f)) clockPart = 3;
            if (clockPart != part)
                continue;

            if (color == glm::vec3(1.0f, 1.0f, 0.0f))
                color = glm::vec3(5.0f, 195.0f, 222.0f) / 255.0f;
            vertices.insert(vertices.end(), {
                -vertex[0], vertex[1], vertex[2],
                -vertex[3], vertex[4], vertex[5],
                color.r, color.g, color.b
            });
        }
        parts.push_back({firstVertex, (int)vertices.size() / 9 - firstVertex});
    }
    return vertices;
}

static std::vector<float> prepareFelicia()
{
    std::vector<float> vertices(feliciaVertices,
                               feliciaVertices + feliciaVertexCount * 8);
    float minimumZ = vertices[2];
    for (size_t i = 0; i < vertices.size(); i += 8)
        minimumZ = std::min(minimumZ, vertices[i + 2]);

    for (size_t i = 0; i < vertices.size(); i += 8)
    {
        float x = vertices[i], y = vertices[i + 1], z = vertices[i + 2];
        float nx = vertices[i + 3], ny = vertices[i + 4], nz = vertices[i + 5];
        vertices[i] = -x * 1.6f;
        vertices[i + 1] = (z - minimumZ) * 1.6f - 0.3f;
        vertices[i + 2] = y * 1.6f;
        vertices[i + 3] = -nx;
        vertices[i + 4] = nz;
        vertices[i + 5] = ny;
    }
    return vertices;
}

static void error_callback(int, const char* description) { fputs(description, stderr); }

static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
		glfwSetWindowShouldClose(window, GL_TRUE);
	Application* application = (Application*)glfwGetWindowUserPointer(window);
	application->handleKey(key, action);
}

static void window_focus_callback(GLFWwindow*, int) { printf("window_focus_callback \n"); }

static void window_iconify_callback(GLFWwindow*, int) { printf("window_iconify_callback \n"); }

static void window_size_callback(GLFWwindow* window, int width, int height) {
	printf("resize %d, %d \n", width, height);
	Application* application = (Application*)glfwGetWindowUserPointer(window);
	application->resize(width, height);
}

static void cursor_callback(GLFWwindow* window, double x, double y) {
	Application* application = (Application*)glfwGetWindowUserPointer(window);
	application->handleMouse(x, y);
}

static void button_callback(GLFWwindow* window, int button, int action, int mods) {
	Application* application = (Application*)glfwGetWindowUserPointer(window);
	application->handleMouseButton(button, action, mods);
}


void Application::handleKey(int key, int action)
{
    if (action != GLFW_PRESS)
        return;

    if (key >= GLFW_KEY_1 && key <= GLFW_KEY_7)
    {
        activeScene = key - GLFW_KEY_1;
        if (activeScene == 3)
            glfwSetWindowTitle(window, bezierScene->getWindowTitle().c_str());
        else if (activeScene == 5)
            glfwSetWindowTitle(window, "Instancing | 10000 krikov + 1000 stromov | 3 draw calls");
        else
            glfwSetWindowTitle(window, activeScene == 1 ? lightingScene->getWindowTitle() : "ZPG");
        printf("Scene %d\n", activeScene + 1);
        return;
    }

    if (activeScene == 3)
    {
        if (key == GLFW_KEY_TAB)
        {
            bezierScene->selectNextPoint();
            glfwSetWindowTitle(window, bezierScene->getWindowTitle().c_str());
        }
        return;
    }

    if (activeScene == 1 && key == GLFW_KEY_R)
        lightingScene->resetCamera();

    if (activeScene == 2 && key == GLFW_KEY_F)
        forestScene->toggleFlashlight();
}

void Application::handleMouse(double x, double y)
{
    if ((activeScene >= 1 && activeScene <= 6)
        && glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
    {
        Camera& activeCamera = activeScene == 1 ? lightingScene->getCamera()
                             : activeScene == 3 ? bezierScene->getCamera()
                             : activeScene == 4 ? solarSystemScene->getCamera()
                             : activeScene == 5 ? instancingScene->getCamera()
                             : activeScene == 6 ? classroomScene->getCamera()
                             : forestScene->getCamera();
        activeCamera.look((float)(x - mouseX), (float)(y - mouseY));
    }
    mouseX = x;
    mouseY = y;
}

void Application::handleMouseButton(int button, int action, int mods)
{
    if (activeScene == 3 && button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        double x, y;
        int width, height;
        glfwGetCursorPos(window, &x, &y);
        glfwGetWindowSize(window, &width, &height);
        bezierScene->processClick(x, y, width, height, (mods & GLFW_MOD_SHIFT) != 0);
        glfwSetWindowTitle(window, bezierScene->getWindowTitle().c_str());
    }
    if (activeScene == 2 && button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        glfwGetCursorPos(window, &clickX, &clickY);
        pendingForestClick = true;
    }
}

void Application::resize(int width, int height)
{
    framebufferWidth = width;
    framebufferHeight = height;
    glViewport(0, 0, width, height);
    if (lightingScene != nullptr)
        lightingScene->resize(width, height);
    if (solarSystemScene != nullptr)
        solarSystemScene->resize(width, height);
    if (forestScene != nullptr)
        forestScene->resize(width, height);
    if (classroomScene != nullptr)
        classroomScene->resize(width, height);
    if (bezierScene != nullptr)
        bezierScene->resize(width, height);
    if (instancingScene != nullptr)
        instancingScene->resize(width, height);
}

void Application::run()
{
	// Initialize GLFW
	if (!glfwInit())
		exit(EXIT_FAILURE);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_STENCIL_BITS, 8);
	window = glfwCreateWindow(640, 480, "ZPG", NULL, NULL);
	if (!window)
	{
		glfwTerminate();
		exit(EXIT_FAILURE);
	}
	glfwMakeContextCurrent(window);
	glfwSwapInterval(1);

	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
	{
		printf("GLAD initialization failed\n");
		return;
	}

	printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
	printf("Vendor %s\n", glGetString(GL_VENDOR));
	printf("Renderer %s\n", glGetString(GL_RENDERER));
	printf("GLSL %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	int major, minor, revision;
	glfwGetVersion(&major, &minor, &revision);
	printf("Using GLFW %i.%i.%i\n", major, minor, revision);
	GLint textureUnits;
	glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &textureUnits);
	printf("Texture units: %d\n", textureUnits);

	glfwSetWindowUserPointer(window, this);

	// Set GLFW callback functions
	glfwSetErrorCallback(error_callback);


	glfwSetCursorPosCallback(window, cursor_callback);

    glfwSetKeyCallback(window, key_callback);
    
	glfwSetMouseButtonCallback(window, button_callback);

	glfwSetWindowFocusCallback(window, window_focus_callback);

	glfwSetWindowIconifyCallback(window, window_iconify_callback);

	glfwSetFramebufferSizeCallback(window, window_size_callback);
	glfwGetCursorPos(window, &mouseX, &mouseY);

	// Get framebuffer size and set the viewport
	int width, height;
	glfwGetFramebufferSize(window, &width, &height);
	resize(width, height);


    {
        ShaderProgram shader("shaders/basic.vert", "shaders/basic.frag");

        float triangle[] = {
            0.0f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
            0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
           -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f
        };
        Model triangleModel(triangle, 3);
        Model sphereModel(sphere, 2880);
        Model treeModel(tree, 92814);
        Model bushesModel(bushes, 8730);
        Model loginModel(points, vertexCount);
        Model sunModel(sun, 11520, 9, 3, 6);
        Model earthModel(earth, 11520, 9, 3, 6);
        Model moonModel(moon, 11520, 9, 3, 6);
        Model groundModel(plain, 6, 8, 3, 6, 2);
        std::vector<float> preparedFelicia = prepareFelicia();
        Model feliciaModel(preparedFelicia.data(), feliciaVertexCount, 8, 3, 3);
        std::vector<ModelPart> clockParts;
        std::vector<float> preparedClock = prepareClock(clockParts);
        Model clockModel(preparedClock.data(), clockVertexCount, 9, 6);
        clockModel.parts = clockParts;
        Model kerbalModel(kerbalVertices, kerbalVertexCount, 8);
        Model starshipModel(starshipVertices, starshipVertexCount, 8);
        Model classroomModel(classroomVertices, classroomVertexCount,
                             8, 3, 6, 2);
        Model chairModel(chairVertices, chairVertexCount,
                         8, 3, 6, 2);
        Model tableModel(tableVertices, tableVertexCount,
                         8, 3, 6, 2);
        Model shrekModel(shrekVertices, shrekVertexCount,
                         8, 3, 6, 2);
        Model fionaModel(fionaVertices, fionaVertexCount,
                         8, 3, 6, 2);
        Model toiletModel(toiletVertices, toiletVertexCount,
                          8, 3, 6, 2);
        // Lamp layout: 24 glass vertices, 2880 bulb vertices, then the frame.
        Model lampModel(lampVertices + 2904 * 8, lampVertexCount - 2904, 8, 3, 6, 2);
        Model lampBulbModel(lampVertices + 24 * 8, 2880, 8);

        scenes.resize(7);
        BezierScene bezier(scenes[3], groundModel, sphereModel, feliciaModel);
        bezierScene = &bezier;
        ForestScene forest(scenes[2], sphereModel, treeModel, bushesModel,
                           groundModel, clockModel, loginModel, shrekModel,
                           fionaModel, toiletModel, lampModel, lampBulbModel);
        forestScene = &forest;
        InstancingScene instancing(scenes[5], groundModel, treeModel, bushesModel);
        instancingScene = &instancing;
        ClassroomScene classroom(scenes[6], classroomModel, chairModel,
                                 tableModel, groundModel, shrekModel);
        classroomScene = &classroom;
        scenes[0].add(DrawableObject(&triangleModel, &shader, glm::vec3(0.0f),
                                    1.2f, glm::vec3(1.0f), true));
        LightingScene sphereLighting(scenes[1], sphereModel);
        lightingScene = &sphereLighting;
        SolarSystemScene solarSystem(scenes[4], sunModel, earthModel, moonModel,
                                     starshipModel, kerbalModel);
        solarSystemScene = &solarSystem;
        resize(width, height);

        for (int i = 0; i < 5; i++)
        {
            if (i == 1 || i == 2 || i == 3) continue;
            scenes[i].add(DrawableObject(&loginModel, &shader, glm::vec3(0.55f, -0.88f, -0.8f),
                                         0.3f, glm::vec3(1.0f, 0.8f, 0.2f)));
        }

        glEnable(GL_DEPTH_TEST);
        glEnable(GL_STENCIL_TEST);
        glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

        
        float previousTime = (float)glfwGetTime();
        while (!glfwWindowShouldClose(window))
        {
            float time = (float)glfwGetTime();
            float deltaTime = time - previousTime;
            previousTime = time;
            if (activeScene >= 1 && activeScene <= 6)
            {
                float forward = (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
                              - (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS);
                float right = (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
                            - (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS);
                float vertical = (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
                               - (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS);
                Camera& activeCamera = activeScene == 1 ? lightingScene->getCamera()
                                     : activeScene == 3 ? bezierScene->getCamera()
                                     : activeScene == 4 ? solarSystemScene->getCamera()
                                     : activeScene == 5 ? instancingScene->getCamera()
                                     : activeScene == 6 ? classroomScene->getCamera()
                                     : forestScene->getCamera();
                float speed = activeScene == 5 ? 40.0f : 4.0f;
                activeCamera.move(forward * speed * deltaTime, right * speed * deltaTime,
                                  vertical * speed * deltaTime);
            }
            shader.setCamera(activeScene == 4 ? &solarSystemScene->getCamera()
                           : nullptr);
            
            if (activeScene == 1)
                glClearColor(0.025f, 0.025f, 0.035f, 1.0f);
            else if (activeScene == 5)
                glClearColor(0.45f, 0.65f, 0.85f, 1.0f);
            else
                glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            // Clear color and depth buffers.
            glStencilMask(0xFF);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

            if (activeScene == 2)
            {
                forestScene->update(deltaTime);
                forestScene->drawSkybox();
            }
            if (activeScene == 3)
                bezierScene->update(deltaTime);

            scenes[activeScene].draw(activeScene == 3 ? bezierScene->getTime() : time);
            if (activeScene == 3)
                bezierScene->drawGuides();
            if (activeScene == 5)
                instancingScene->draw();

            if (activeScene == 2 && pendingForestClick)
            {
                int windowWidth, windowHeight;
                glfwGetWindowSize(window, &windowWidth, &windowHeight);
                forestScene->processClick(clickX, clickY,
                                          windowWidth, windowHeight,
                                          framebufferWidth, framebufferHeight);
                pendingForestClick = false;
            }

            // Display the rendered frame and process events
            glfwSwapBuffers(window);
            glfwPollEvents();
        }
        scenes.clear();
        lightingScene = nullptr;
        solarSystemScene = nullptr;
        forestScene = nullptr;
        classroomScene = nullptr;
        bezierScene = nullptr;
        instancingScene = nullptr;
    }
    glfwDestroyWindow(window);
    glfwTerminate();
}
