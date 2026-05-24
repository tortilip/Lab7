#define GLEW_DLL
#define GLFW_DLL

#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "GpuProgram.h"
#include "Model.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

glm::vec3 cameraPosition = glm::vec3(0.0f, 0.0f, 4.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

const unsigned int SCR_WIDTH = 512;
const unsigned int SCR_HEIGHT = 512;

float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;

bool firstMouse = true;
float yaw = -90.0f;
float pitch = 0.0f;
float fov = 45.0f;
float deltaTime = 0.0f;
float lastFrame = 0.0f;

float baseAngle = 0.0f;
float upperAngle = 0.0f;
float forkMove = 0.0f;

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn) {
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    glm::vec3 front;

    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

    cameraFront = glm::normalize(front);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    fov -= static_cast<float>(yoffset);

    if (fov < 1.0f) fov = 1.0f;
    if (fov > 45.0f) fov = 45.0f;
}

void processInput(GLFWwindow* window) {
    float cameraSpeed = 2.5f * deltaTime;
    float rotationSpeed = 50.0f * deltaTime;
    float moveSpeed = 0.5f * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPosition += cameraSpeed * cameraFront;

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPosition -= cameraSpeed * cameraFront;

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPosition -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPosition += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;

    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
        baseAngle += rotationSpeed;

    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS)
        baseAngle -= rotationSpeed;

    if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) {
        float newAngle = upperAngle + rotationSpeed;

        if (newAngle <= 60.0f)
            upperAngle = newAngle;
    }

    if (glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS) {
        float newAngle = upperAngle - rotationSpeed;

        if (newAngle >= -60.0f)
            upperAngle = newAngle;
    }

    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS) {
        float newMove = forkMove + moveSpeed;

        if (newMove <= 0.35f)
            forkMove = newMove;
    }

    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS) {
        float newMove = forkMove - moveSpeed;

        if (newMove >= -0.35f)
            forkMove = newMove;
    }
}

int main() {
    std::cout << "Hello World!" << std::endl;

    if (!glfwInit()) {
        std::cerr << "ERROR: glfwInit failed" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "ASSIMP Model Demo", nullptr, nullptr);

    if (!window) {
        std::cerr << "ERROR: glfwCreateWindow failed" << std::endl;
        glfwTerminate();
        return -2;
    }

    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;

    GLenum ret = glewInit();

    if (ret != GLEW_OK) {
        std::cerr << "GLEW ERROR: " << glewGetErrorString(ret) << std::endl;
        glfwTerminate();
        return -3;
    }

    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glEnable(GL_DEPTH_TEST);

    GpuProgram shader("vertex.vert", "fragment.frag");

    Model myModel("model.obj");

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        glClearColor(0.25f, 0.25f, 0.25f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(
            glm::radians(fov),
            static_cast<float>(SCR_WIDTH) / static_cast<float>(SCR_HEIGHT),
            0.1f,
            100.0f
        );

        glm::mat4 view = glm::lookAt(
            cameraPosition,
            cameraPosition + cameraFront,
            cameraUp
        );

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::scale(model, glm::vec3(1.0f));

        glm::vec3 lightPos = glm::vec3(1.5f, 1.5f, 2.0f);

        shader.Use();

        shader.SetUniform("model", glm::value_ptr(model), false);
        shader.SetUniform("view", glm::value_ptr(view), false);
        shader.SetUniform("projection", glm::value_ptr(projection), false);

        shader.SetUniform("viewPos", cameraPosition.x, cameraPosition.y, cameraPosition.z);

        shader.SetUniform("light.position", lightPos.x, lightPos.y, lightPos.z);
        shader.SetUniform("light.ambient", 0.2f, 0.2f, 0.2f);
        shader.SetUniform("light.diffuse", 0.8f, 0.8f, 0.8f);
        shader.SetUniform("light.specular", 1.0f, 1.0f, 1.0f);

        shader.SetUniform("material.ambient", 0.45f, 0.20f, 0.08f);
        shader.SetUniform("material.diffuse", 0.70f, 0.32f, 0.12f);
        shader.SetUniform("material.specular", 0.50f, 0.50f, 0.50f);
        shader.SetUniform("material.shininess", 32.0f);

        myModel.Draw(shader, baseAngle, upperAngle, forkMove);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}