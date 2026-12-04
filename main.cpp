#include <iostream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/transform.hpp>

#include "camera.h"
#include "shader.h"
#include "fpscontrols.h"
#include "navigationcontrols.h"
#include "object.h"
#include "pointlight.h"

#include "renderer.h"

using namespace std;

int main()
{
    string path = "/home/formation/Documents/tp_note_opengl/tp_note_opengl";
/////////////////////////Initialisation de GLFW/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    if(!glfwInit()){
        fprintf(stderr, "Failed to initialize GLFW\n");
        return -1;
    }


    glfwWindowHint(GLFW_SAMPLES, 4); //antialiasing
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); //version 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); //version core

    // Cull triangles which normal is not towards the camera
    glEnable(GL_CULL_FACE);


/////////////////////////Ouverture de la fenêtre/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //définition de la taille de la fenêtre
    int width;
    int height;

    GLFWmonitor* primary = glfwGetPrimaryMonitor();
    glfwGetMonitorWorkarea(primary,nullptr,nullptr, &width, &height);


    GLFWwindow* window = glfwCreateWindow(width,height,"OpenGL_API",NULL,NULL);
    glfwSwapInterval(1);
    if (window==NULL){
        fprintf(stderr, "Failed to open GLFW window. If you have an Intel GPU, they are not 3.3 compatible. Try the 2.1 version of the tutorials.\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);



/////////////////////////Initialisation de GLEW/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //Initialise GLEW
    glewExperimental=true;
    if (glewInit() != GLEW_OK){
        fprintf(stderr, "Failed to initialize GLEW\n");
        return -1;
    }


/////////////////////////Création du renderer, qui permettra de faire les dessins///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    VertexArray va;
    va.Bind();


    Renderer renderer;


/////////////////////////Instenciation de la camera///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Camera camera(width, height);
    //On ajoute les contrôles à la camera

/////////////////////////Instenciation des shaders///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Shader shader(path+"/shaders/SimpleVertexShader.vertexshader", path+"/shaders/SimpleFragmentShader.fragmentshader");
    shader.Bind();



    camera.Bind(&shader);



    shader.Unbind();
    shader.Bind();

    Object plan(path+"/obj/scene3.obj", path+"/textures/map_monde.png");
    plan.position.x = 0;
    plan.position.y = 0;
    plan.position.z = 0;

    Object o(path+"/obj/remixotron-plane-5675.obj",path+"/textures/texture_suzanne.png");

    //Object o(path+"/obj/dora1.obj",path+"/textures/dora1.png");
    //Object o2("/home/FGeniet/ENSG/2022-2023/OpenGL/opengl_api_tsi/obj/dora2.obj","/home/FGeniet/ENSG/2022-2023/OpenGL/opengl_api_tsi/textures/dora2.png");
    //Object o("/home/FGeniet/ENSG/2022-2023/OpenGL/opengl_api_tsi/obj/cube2.obj","/home/FGeniet/ENSG/2022-2023/OpenGL/opengl_api_tsi/textures/marbre.png");

    camera.position.x = -1;
    camera.position.y = 5;
    camera.position.z = 5;
    camera.horizontalAngle = 0;
    glm::mat4 p = camera.getProjectionMatrix();
    glm::mat4 v = camera.getViewMatrix();
    glm::mat4 m = o.getModelMatrix();

    glm::mat4 mvp = p*v*m;




    //shader.setUniformMat4f("MVP",mvp);

    shader.setUniformMat4f("MVP",mvp);
    shader.setUniformMat4f("M", m);

    PointLight pl(glm::vec3(0,1000,0), glm::vec3(1,1,1), 200000);
    pl.Bind(&shader);



/////////////////////////On crée les contrôles/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    NavigationControls controls(window, &camera,&pl, &o);

/////////////////////////Boucle de rendu/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////




    // Assure que l'on peut capturer la touche d'échappement enfoncée ci-dessous
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);

    //On indique la couleur de fond
    glClearColor(0.5f, 0.5f, 0.5f, 0.0f);

    //On autorise les tests de profondeur

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    float lastTime = glfwGetTime();
    float currentTime, deltaTime;
    camera.Bind(&shader);
    float temps=0.0;

    while(glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS && !glfwWindowShouldClose(window)){



        ////////////////On commence par update le temps///////////////

        renderer.Clear();



        currentTime = glfwGetTime();
        deltaTime = currentTime-lastTime;
        lastTime = currentTime;
        temps=(temps+1.0);

        ////////////////Mouvement de la source de lumière///////////////

        pl.position.z = 1000*sin(temps/500.0);
        pl.position.y = 1000*cos(temps/500.0);

        ////////////////On bouge la camera///////////////

        float speed=10.0;
        //float test = currentTime;
        //o.rotationAngles.y=test;
        //camera.horizontalAngle+=test;
        camera.position+=controls.direction*deltaTime*speed;
        controls.update(deltaTime, &shader);
        camera.computeMatrices(width, height);
        p = camera.getProjectionMatrix();
        v = camera.getViewMatrix();


        ////////////////On accroche la position de la caméra et de l'avion/////////////////
        glm::vec3 pos_cam_obj(0,//Décalage latéral
                              -0.5,//Décalage vertical
                              2);//Décalage vers l'avant

        o.position = camera.position+controls.direction*pos_cam_obj[2]+controls.up*pos_cam_obj[1]+controls.right*pos_cam_obj[0];


        ///////////////Rendu de l'avion//////////////////

        m = o.getModelMatrix();
        shader.setUniformMat4f("MVP",p*v*m);
        shader.setUniformMat4f("M", m);
        renderer.Draw(va, o, shader);

        ////////////////Rendu du plan///////////////

        m = plan.getModelMatrix();
        shader.setUniformMat4f("MVP",p*v*m);
        shader.setUniformMat4f("M", m);
        renderer.Draw(va,plan,shader);

        ////////////////Partie rafraichissement de l'image et des évènements///////////////

        //Swap buffers : frame refresh
        glfwSwapBuffers(window);
        //get the events
        glfwPollEvents();
    }
    glfwTerminate();




    return 0;
}
