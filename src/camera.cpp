#include "../include/camera.h"

#include <GLFW/glfw3.h>

float camYaw = 0.0f;
float camPitch = 0.1f;
float camDist = 26.0f;
float g_time = 0.0f;

static bool mousePressed = false;
static double lastMouseX = 0.0;
static double lastMouseY = 0.0;

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            mousePressed = true;
            glfwGetCursorPos(window, &lastMouseX, &lastMouseY);
        }
        else if (action == GLFW_RELEASE) {
            mousePressed = false;
        }
    }
}

void cursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
    if (mousePressed) {
        const float dx = (float)(xpos - lastMouseX);
        const float dy = (float)(ypos - lastMouseY);
        camYaw += dx * 0.005f;
        camPitch += dy * 0.005f;
        if (camPitch > 1.4f) camPitch = 1.4f;
        if (camPitch < -1.4f) camPitch = -1.4f;
        lastMouseX = xpos;
        lastMouseY = ypos;
    }
}

void scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    camDist -= (float)yoffset * 1.0f;
    if (camDist < 12.0f) camDist = 12.0f;
    if (camDist > 50.0f) camDist = 50.0f;
}
