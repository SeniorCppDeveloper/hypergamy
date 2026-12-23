#include "../include/camera.h"
#include "../include/draw.h"
#include "../include/scene.h"

#include <GLFW/glfw3.h>
#include <GL/glu.h>
#include <cmath>

#ifndef GL_MULTISAMPLE
#define GL_MULTISAMPLE 0x809D
#endif

static void display(GLFWwindow* win) {
    int w, h;
    glfwGetFramebufferSize(win, &w, &h);
    if (h == 0) h = 1;
    const float aspect = (float)w / (float)h;

    glViewport(0, 0, w, h);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, aspect, 0.5, 150.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    const float camX = camDist * cos(camPitch) * sin(camYaw);
    const float camY = camDist * sin(camPitch);
    const float camZ = camDist * cos(camPitch) * cos(camYaw);

    gluLookAt(camX, camY, camZ, -3.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);

    setupLighting();

    for (const auto& l : leftLines) drawLine3D(l);
    for (const auto& l : rightLines) drawLine3D(l);

    for (const auto& p : leftMen) drawSphere(p.x, p.y, p.z, 0.28f, 0.85f, 0.10f, 0.15f, false);
    for (const auto& p : leftWomen) drawSphere(p.x, p.y, p.z, 0.28f, 0.05f, 0.05f, 0.05f, false);
    for (const auto& p : rightMen) {
        const float pulse = 0.8f + 0.2f * sin(g_time * 4.0f);
        drawSphere(p.x, p.y, p.z, 0.30f, 0.10f, 0.55f * pulse, 0.95f, true);
    }
    for (const auto& p : rightWomen) drawSphere(p.x, p.y, p.z, 0.28f, 0.05f, 0.05f, 0.05f, false);

    const float topY = START_Y + LEVELS * SPACING + 0.6f;
    const float scale = 0.45f;

    drawWordMAN(-14.0f - scale * 1.5f, topY, 0.0f, scale);
    drawWordWOMAN(-9.0f - scale * 2.5f, topY, 0.0f, scale);
    drawWordMAN(1.0f - scale * 1.5f, topY, 0.0f, scale);
    drawWordWOMAN(6.0f - scale * 2.5f, topY, 0.0f, scale);

    glfwSwapBuffers(win);
}

int main() {
    if (!glfwInit()) return 1;

    glfwWindowHint(GLFW_SAMPLES, 4);
    GLFWwindow* win = glfwCreateWindow(1400, 900, "hypergamy", nullptr, nullptr);
    if (!win) {
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(win);
    glfwSwapInterval(1);

    glfwSetMouseButtonCallback(win, mouseButtonCallback);
    glfwSetCursorPosCallback(win, cursorPosCallback);
    glfwSetScrollCallback(win, scrollCallback);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);

    buildScene();

    double last = glfwGetTime();
    while (!glfwWindowShouldClose(win)) {
        const double now = glfwGetTime();
        g_time += (float)(now - last);
        last = now;

        if (glfwGetKey(win, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(win, 1);
        if (glfwGetKey(win, GLFW_KEY_R) == GLFW_PRESS) {
            buildScene();
            glfwWaitEventsTimeout(0.3);
        }

        display(win);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
