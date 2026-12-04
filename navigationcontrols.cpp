#include "navigationcontrols.h"
#include "imgui/imgui.h"

NavigationControls::NavigationControls(GLFWwindow *window, Camera *camera, PointLight *pl, Object *o):Controls(window, camera,o), lastPosCursor(-1,-1), interface(pl, o, window)
{
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    mouseSpeed = 0.02;
    glm::vec3 direction(
        cos(m_Camera->verticalAngle) * sin(m_Camera->horizontalAngle),
        sin(m_Camera->verticalAngle),
        cos(m_Camera->verticalAngle) * cos(m_Camera->horizontalAngle)
        );
    glm::vec3 right;
    glm::vec3 up;
}

void NavigationControls::update(float deltaTime, Shader *shader)
{
    m_Object->position.x+=deltaTime*m_Object->speed;
    ImGuiIO& io = ImGui::GetIO();
    io.AddMouseButtonEvent(1, 0);

    // On test d'abord si on est sur la fenêtre imgui ou pas
    if (!io.WantCaptureMouse){

        //int state = glfwGetMouseButton(m_Window, GLFW_MOUSE_BUTTON_LEFT);
        //double xpos, ypos;
        //glfwGetCursorPos(m_Window, &xpos, &ypos);
        //if(state == GLFW_PRESS){
        //    if (lastPosCursor.x!=-1){
        //        m_Camera->horizontalAngle+= mouseSpeed * deltaTime * float( xpos-lastPosCursor.x );
        //        m_Camera->verticalAngle  += mouseSpeed * deltaTime * float( ypos-lastPosCursor.y );
        //    }
       //     lastPosCursor.x = xpos;
        //    lastPosCursor.y = ypos;
        //}
        //else{
        //   lastPosCursor = glm::vec2(-1,-1);
        //}
        glm::vec3 obj_direction(
            cos(m_Object->rotationAngles.x) * sin(m_Object->rotationAngles.y),
            sin(m_Object->rotationAngles.x),
            cos(m_Object->rotationAngles.x) * cos(m_Object->rotationAngles.y)
            );

        glm::vec3 obj_right = glm::vec3(
            sin(m_Object->rotationAngles.x - 3.14f/2.0f),
            0,
            cos(m_Object->rotationAngles.x - 3.14f/2.0f)
            );

        glm::vec3 obj_up = glm::cross( obj_right, obj_direction );
        //m_Object->position+=obj_direction*deltaTime*m_Object->speed;
        glm::vec3 direction(
            cos(m_Camera->verticalAngle) * sin(m_Camera->horizontalAngle),
            sin(m_Camera->verticalAngle),
            cos(m_Camera->verticalAngle) * cos(m_Camera->horizontalAngle)
        );

        this->direction = direction;

        // Right vector
        glm::vec3 right = glm::vec3(
            sin(m_Camera->horizontalAngle - 3.14f/2.0f),
            0,
            cos(m_Camera->horizontalAngle - 3.14f/2.0f)
        );
        this->right = right;
        // Up vector : perpendicular to both direction and right
        glm::vec3 up = glm::cross( right, direction );
        this -> up = up;


        // Move forward
        if (glfwGetKey(m_Window, GLFW_KEY_W ) == GLFW_PRESS){
            //m_Camera->position += direction * deltaTime * speed;
            if(m_Object->speed<50)
            m_Object->speed+=0.1;

        }
        // Move backward
        if (glfwGetKey(m_Window, GLFW_KEY_S ) == GLFW_PRESS){
            //m_Camera->position -= direction * deltaTime * speed;
            if(m_Object->speed>5)
            m_Object->speed-=0.1;
        }
        // Strafe right
        if (glfwGetKey(m_Window, GLFW_KEY_D ) == GLFW_PRESS){
            //m_Camera->position += right * deltaTime * speed;
            //m_Object->rotationAngles-=obj_up*float(0.1);
            m_Object->rotationAngles.y-=0.1;
            m_Camera->horizontalAngle-=0.1;
        }
        // Strafe left
        if (glfwGetKey(m_Window, GLFW_KEY_A ) == GLFW_PRESS){
            //m_Camera->position -= right * deltaTime * speed;
            //m_Object->rotationAngles+=obj_up*float(0.1);
            m_Object->rotationAngles.y+=0.1;
            m_Camera->horizontalAngle+=0.1;
        }
        // go up
        if (glfwGetKey(m_Window, GLFW_KEY_SPACE ) == GLFW_PRESS){
            m_Object->rotationAngles.x-=0.1;
            //m_Object->rotationAngles-=obj_right*float(0.1);
        }
        // go down
        if (glfwGetKey(m_Window, GLFW_KEY_LEFT_SHIFT ) == GLFW_PRESS){
            m_Object->rotationAngles.x+=0.1;
            //m_Object->rotationAngles+=obj_right*float(0.1);
        }
    }

    interface.Draw();
    interface.Bind(shader);

}
