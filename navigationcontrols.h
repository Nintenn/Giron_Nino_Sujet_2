#ifndef NAVIGATIONCONTROLS_H
#define NAVIGATIONCONTROLS_H

#include "controls.h"
#include "userinterface.h"

class NavigationControls : public Controls
{
public:
    NavigationControls(GLFWwindow* window, Camera *camera, PointLight *pl, Object *o);
    void update(float deltaTime, Shader *shader);
    glm::vec3 direction;
    glm::vec3 right;
    glm::vec3 up;
private:
    glm::vec2 lastPosCursor;
    UserInterface interface;
};

#endif // NAVIGATIONCONTROLS_H
