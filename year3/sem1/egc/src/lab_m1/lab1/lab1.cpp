#include "lab_m1/lab1/lab1.h"

#include <vector>
#include <iostream>

using namespace std;
using namespace m1;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.cpp`.
 */


Lab1::Lab1()
{
    // TODO(student): Never forget to initialize class variables!
	backgroundColor = glm::vec3(0, 0, 0);
	meshIndex = 0;
	objX = 0;
	objY = 0;
	objZ = -2;
    animationX = -2;
    animationY = 0;
    animationZ = 0;
	mousePressed = false;
	startAnimation = false;
    theta = M_PI;
}


Lab1::~Lab1()
{
}


void Lab1::Init()
{
    // Load a mesh from file into GPU memory. We only need to do it once,
    // no matter how many times we want to draw this mesh.
    {
        Mesh* mesh = new Mesh("box");
        mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "box.obj");
        Mesh* mesh1 = new Mesh("bunny");
        mesh1->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "animals"), "bunny.obj");
        meshes[mesh->GetMeshID()] = mesh;
        meshes[mesh1->GetMeshID()] = mesh1;
    }

    {
        Mesh* mesh = new Mesh("teapot");
        mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "teapot.obj");
        Mesh* mesh1 = new Mesh("sphere");
        mesh1->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "sphere.obj");
        meshes[mesh->GetMeshID()] = mesh;
        meshes[mesh1->GetMeshID()] = mesh1;
    }

    // TODO(student): Load some more meshes. The value of RESOURCE_PATH::MODELS
    // is actually a path on disk, go there and you will find more meshes.

}


void Lab1::FrameStart()
{
}


void Lab1::Update(float deltaTimeSeconds)
{
    glm::ivec2 resolution = window->props.resolution;

    // Sets the clear color for the color buffer

    // TODO(student): Generalize the arguments of `glClearColor`.
    // You can, for example, declare three variables in the class header,
    // that will store the color components (red, green, blue).
    glClearColor(backgroundColor.r, backgroundColor.g, backgroundColor.b, 1);

    // Clears the color buffer (using the previously set color) and depth buffer
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);

    // Render the object
    if (startAnimation) {
       /* double seconds_since_start = difftime(time(0), startTime);
        double maxSeconds = 5;
        double procent = seconds_since_start / maxSeconds;
        if (procent > 1) {
            startAnimation = false;
            animationX = 0;
            animationY = 2;
            animationZ = 0;
        } else {
			double theta = procent * M_PI; // worong formula but idea is ok, correct formula are as bellow
            animationX = 2 * sin(theta);
            animationY = 2 * cos(theta);
        }*/
        if (theta >= 0) {
            theta -= deltaTimeSeconds * M_PI / 3;
            animationX = 2 * cos(theta);
            animationY = 2 * sin(theta);
        }
        else {
            startAnimation = false;
            theta = M_PI;
            animationX = -2;
            animationY = 0;
            animationZ = 0;
        }
    }
    RenderMesh(meshes["box"], glm::vec3(animationX, animationY, animationZ), glm::vec3(0.5f));

    // Render the object again but with different properties
	string meshId = "";
    switch (meshIndex)
    {
	case 0:
		meshId = "box";
		break;
	case 1:
		meshId = "teapot";
		break;
	case 2:
		meshId = "sphere";
		break;
    default:
		meshId = "box";
        break;
    }
    RenderMesh(meshes[meshId], glm::vec3(objX, objY, objZ));

    // TODO(student): We need to render (a.k.a. draw) the mesh that
    // was previously loaded. We do this using `RenderMesh`. Check the
    // signature of this function to see the meaning of its parameters.
    // You can draw the same mesh any number of times.
    RenderMesh(meshes["bunny"], glm::vec3(2, 1, -5), glm::vec3(0.05f));

}


void Lab1::FrameEnd()
{
    DrawCoordinateSystem();
}


/*
 *  These are callback functions. To find more about callbacks and
 *  how they behave, see `input_controller.h`.
 */


void Lab1::OnInputUpdate(float deltaTime, int mods)
{
    // Treat continuous update based on input

    // TODO(student): Add some key hold events that will let you move
    // a mesh instance on all three axes. You will also need to
    // generalize the position used by `RenderMesh`.
    // 
    if (!mousePressed) {
        if (window->KeyHold(GLFW_KEY_W)) {
            objZ -= deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_S)) {
            objZ += deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_A)) {
            objX -= deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_D)) {
            objX += deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_Q)) {
            objY -= deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_E)) {
            objY += deltaTime;
        }
    }
}


void Lab1::OnKeyPress(int key, int mods)
{
    // Add key press event
    if (key == GLFW_KEY_F) {
        // TODO(student): Change the values of the color components.
		backgroundColor = glm::vec3(0, 0, 1);
    } else if (key == GLFW_KEY_G) {
        backgroundColor = glm::vec3(0, 0, 0);
    } else if (key == GLFW_KEY_H) {
		meshIndex = (meshIndex + 1) % 3;
    } else if (key == GLFW_KEY_J && !startAnimation) {
        startAnimation = true;
        theta = M_PI;
    }

    // TODO(student): Add a key press event that will let you cycle
    // through at least two meshes, rendered at the same position.
    // You will also need to generalize the mesh name used by `RenderMesh`.

}


void Lab1::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Lab1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event
}


void Lab1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
    if (IS_BIT_SET(button, GLFW_MOUSE_BUTTON_RIGHT)) {
		mousePressed = true;
	}
}


void Lab1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
    if (IS_BIT_SET(button, GLFW_MOUSE_BUTTON_RIGHT)) {
        mousePressed = false;
    }
}


void Lab1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
    // Treat mouse scroll event
}


void Lab1::OnWindowResize(int width, int height)
{
    // Treat window resize event
}
