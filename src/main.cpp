#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "Mesh.h"
#include "Renderer.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <algorithm>

static double g_lastX = 0.0, g_lastY = 0.0;
static bool g_leftMouseDown = false;
static float g_orbitYaw = 0.0f;
static float g_orbitPitch = 20.0f;
static float g_orbitDistance = 5.0f;

static void cursor_callback(GLFWwindow *window, double xpos, double ypos)
{
    ImGuiIO &io = ImGui::GetIO();
    if (io.WantCaptureMouse)
    {
        g_lastX = xpos;
        g_lastY = ypos;
        return;
    }
    if (!g_leftMouseDown)
    {
        g_lastX = xpos;
        g_lastY = ypos;
        return;
    }
    float xoffset = float(xpos - g_lastX);
    float yoffset = float(ypos - g_lastY);
    const float sensitivity = 0.15f;
    g_orbitYaw += xoffset * sensitivity;
    g_orbitPitch += -yoffset * sensitivity;
    g_orbitPitch = std::clamp(g_orbitPitch, -89.0f, 89.0f);
    g_lastX = xpos;
    g_lastY = ypos;
}

static void mouse_button_callback(GLFWwindow *window, int button, int action, int mods)
{
    ImGuiIO &io = ImGui::GetIO();
    if (io.WantCaptureMouse)
        return;
    if (button == GLFW_MOUSE_BUTTON_LEFT)
    {
        if (action == GLFW_PRESS)
        {
            g_leftMouseDown = true;
            glfwGetCursorPos(window, &g_lastX, &g_lastY);
        }
        else if (action == GLFW_RELEASE)
        {
            g_leftMouseDown = false;
        }
    }
}

static void scroll_callback(GLFWwindow *window, double xoffset, double yoffset)
{
    ImGuiIO &io = ImGui::GetIO();
    if (io.WantCaptureMouse)
        return;
    float factor = (float)std::pow(0.9, yoffset);
    g_orbitDistance *= factor;
    if (g_orbitDistance < 0.01f)
        g_orbitDistance = 0.01f;
}

int main()
{

    if (!glfwInit())
    {
        std::cerr << "Failed to init GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(800, 600, "STL Viewer", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD\n";
        return -1;
    }

    static bool orbitEnabled = true;
    static double lastX = 0.0, lastY = 0.0;
    static bool leftMouseDown = false;
    static float orbitYaw = 0.0f;
    static float orbitPitch = 20.0f;
    static float orbitDistance = 5.0f;
    auto cursor_cb = [](GLFWwindow *window, double xpos, double ypos)
    {
        ImGuiIO &io = ImGui::GetIO();
        if (io.WantCaptureMouse)
        {

            lastX = xpos;
            lastY = ypos;
            return;
        }
        if (!leftMouseDown)
        {
            lastX = xpos;
            lastY = ypos;
            return;
        }
        float xoffset = float(xpos - lastX);
        float yoffset = float(ypos - lastY);
        const float sensitivity = 0.15f;
        orbitYaw += xoffset * sensitivity;
        orbitPitch += -yoffset * sensitivity;
        orbitPitch = std::clamp(orbitPitch, -89.0f, 89.0f);
        lastX = xpos;
        lastY = ypos;
    };

    auto mouse_btn_cb = [](GLFWwindow *window, int button, int action, int mods)
    {
        ImGuiIO &io = ImGui::GetIO();
        if (io.WantCaptureMouse)
            return;
        if (button == GLFW_MOUSE_BUTTON_LEFT)
        {
            if (action == GLFW_PRESS)
            {
                leftMouseDown = true;
                glfwGetCursorPos(window, &lastX, &lastY);
            }
            else if (action == GLFW_RELEASE)
            {
                leftMouseDown = false;
            }
        }
    };

    auto scroll_cb = [](GLFWwindow *window, double xoffset, double yoffset)
    {
        ImGuiIO &io = ImGui::GetIO();
        if (io.WantCaptureMouse)
            return;

        float factor = (float)std::pow(0.9, yoffset);
        orbitDistance *= factor;
        if (orbitDistance < 0.01f)
            orbitDistance = 0.01f;
    };

    glfwSetCursorPosCallback(window, cursor_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetScrollCallback(window, scroll_callback);

    glEnable(GL_DEPTH_TEST);
    glViewport(0, 0, 800, 600);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 410");

    Mesh mesh;
    if (!mesh.loadSTL("assets/Dragon.stl"))
    {
        std::cerr << "Failed to load STL\n";
        return -1;
    }

    std::cout << "Loaded vertices: " << mesh.vertices.size() << "\n";
    std::cout << "Mesh center: " << mesh.getCenter().x << ", " << mesh.getCenter().y << ", " << mesh.getCenter().z << "\n";
    std::cout << "Mesh radius: " << mesh.getRadius() << "\n";

    Renderer renderer;
    renderer.uploadMesh(mesh);

    glm::vec3 meshRotation(0.0f);

    glm::vec3 meshCenter = mesh.getCenter();
    float meshRadius = mesh.getRadius();

    float initialScale = 1.0f;
    if (meshRadius > 0.0f)
    {
        initialScale = 1.0f / meshRadius;

        if (initialScale > 10.0f)
            initialScale = 10.0f;
        if (initialScale < 0.01f)
            initialScale = 0.01f;
    }
    glm::vec3 meshScale(initialScale);

    float camDist = meshRadius * 3.0f + 1.0f;
    g_orbitDistance = camDist;

    float zNear = std::max(0.01f, camDist - meshRadius * 5.0f);
    float zFar = camDist + meshRadius * 5.0f + 10.0f;

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        static bool showWireframe = false;
        static bool enableCulling = true;

        ImGui::Begin("Transform");
        ImGui::SliderFloat3("Rotation", &meshRotation[0], -180.0f, 180.0f);
        ImGui::SliderFloat3("Scale", &meshScale[0], 0.1f, 5.0f);
        ImGui::Separator();
        ImGui::Text("Vertices: %zu", mesh.vertices.size());
        ImGui::Text("Center: %.3f, %.3f, %.3f", meshCenter.x, meshCenter.y, meshCenter.z);
        ImGui::Text("Radius: %.3f", meshRadius);
        ImGui::Separator();
        ImGui::Checkbox("Wireframe", &showWireframe);
        ImGui::Checkbox("Backface Culling", &enableCulling);
        if (ImGui::Button("Reset View"))
        {
            g_orbitYaw = 0.0f;
            g_orbitPitch = 20.0f;
            g_orbitDistance = camDist;
            meshRotation = glm::vec3(0.0f);
            meshScale = glm::vec3(initialScale);
        }
        ImGui::End();

        if (showWireframe)
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        else
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        if (enableCulling)
        {
            glEnable(GL_CULL_FACE);
            glCullFace(GL_BACK);
        }
        else
        {
            glDisable(GL_CULL_FACE);
        }

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, zNear, zFar);

        float yawRad = glm::radians(g_orbitYaw);
        float pitchRad = glm::radians(g_orbitPitch);
        glm::vec3 dir;
        dir.x = cosf(pitchRad) * sinf(yawRad);
        dir.y = sinf(pitchRad);
        dir.z = cosf(pitchRad) * cosf(yawRad);
        glm::vec3 eye = meshCenter + dir * g_orbitDistance;
        glm::mat4 view = glm::lookAt(eye, meshCenter, glm::vec3(0.0f, 1.0f, 0.0f));

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, -meshCenter);
        model = glm::scale(model, meshScale);
        model = glm::rotate(model, glm::radians(meshRotation.x), glm::vec3(1, 0, 0));
        model = glm::rotate(model, glm::radians(meshRotation.y), glm::vec3(0, 1, 0));
        model = glm::rotate(model, glm::radians(meshRotation.z), glm::vec3(0, 0, 1));

        glm::mat4 mvp = projection * view * model;

        renderer.drawMesh(mesh, mvp);

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
