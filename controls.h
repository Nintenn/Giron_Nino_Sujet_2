#ifndef CONTROLS_H
#define CONTROLS_H

#include "camera.h"
#include <GLFW/glfw3.h>
#include "object.h"
#include "shader.h"

class Controls
{
public:
    Controls(GLFWwindow* window, Camera *camera, Object *o);
    void setSpeed(float newSpeed);

    void setMouseSpeed(float newMouseSpeed);
    virtual void update(float deltaTime, Shader *shader)=0;

protected:
    Camera *m_Camera;
    float speed;
    float mouseSpeed;
    int width,height;
    Object *m_Object;
    GLFWwindow* m_Window;
};

#endif // CONTROLS_H
