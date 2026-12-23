#pragma once

struct GLFWwindow;

extern float camYaw;
extern float camPitch;
extern float camDist;
extern float g_time;

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
void cursorPosCallback(GLFWwindow* window, double xpos, double ypos);
void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
