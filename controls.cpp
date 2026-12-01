#include "controls.h"

Controls::Controls(GLFWwindow* window, Camera *camera, Object *o):m_Camera(camera),m_Window(window), speed(6), mouseSpeed(0.05),m_Object(o)
{
    glfwGetWindowSize(window, &width, &height);
}

void Controls::setSpeed(float newSpeed)
{
    speed = newSpeed;
}

void Controls::setMouseSpeed(float newMouseSpeed)
{
    mouseSpeed = newMouseSpeed;
}

