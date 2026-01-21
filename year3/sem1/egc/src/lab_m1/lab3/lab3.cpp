#include "lab_m1/lab3/lab3.h"

#include <vector>
#include <iostream>

#include "lab_m1/lab3/transform2D.h"
#include "lab_m1/lab3/object2D.h"

using namespace std;
using namespace m1;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.cpp`.
 */


Lab3::Lab3()
{
}


Lab3::~Lab3()
{
}


void Lab3::Init()
{
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    glm::vec3 corner = glm::vec3(0, 0, 0);
    float squareSide = 100;

    // TODO(student): Compute coordinates of a square's center, and store
    // then in the `cx` and `cy` class variables (see the header). Use
    // `corner` and `squareSide`. These two class variables will be used
    // in the `Update()` function. Think about it, why do you need them?

    // Initialize tx and ty (the translation steps)
    translateX = 0;
    translateY = 0;

    // Initialize sx and sy (the scale factors)
    scaleX = 1;
    scaleY = 1;

	cx = squareSide / 2;
	cy = squareSide / 2;

    // Initialize angularStep
    angularStep = 0;
    angularStep1 = 0;
    angularStep2 = 0;
    angularStep3 = 0;
    forward = true;
    forward1 = true;
    bon1X = 500;
    bon1Y = 300;
	bon2X = 800;
	bon2Y = 200;
	bon3X = 950;
	bon3Y = 100;

    Mesh* square1 = object2D::CreateSquare("square1", corner, squareSide, glm::vec3(1, 0, 0), true);
    AddMeshToList(square1);

    Mesh* square2 = object2D::CreateSquare("square2", corner, squareSide, glm::vec3(0, 1, 0));
    AddMeshToList(square2);

    Mesh* square3 = object2D::CreateSquare("square3", corner, squareSide, glm::vec3(0, 0, 1));
    AddMeshToList(square3);

    Mesh* bonus1 = object2D::CreateSquare("bonus1", corner, squareSide, glm::vec3(1, 0, 0), true);
    AddMeshToList(bonus1);

    Mesh* bonus2 = object2D::CreateSquare("bonus2", corner, squareSide, glm::vec3(1, 1, 0), true);
    AddMeshToList(bonus2);

    Mesh* bonus3 = object2D::CreateSquare("bonus3", corner, squareSide, glm::vec3(1, 0, 1), true);
    AddMeshToList(bonus3);
}


void Lab3::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
}


void Lab3::Update(float deltaTimeSeconds)
{
    // TODO(student): Update steps for translation, rotation and scale,
    // in order to create animations. Use the class variables in the
    // class header, and if you need more of them to complete the task,
    // add them over there!

    modelMatrix = glm::mat3(1);
    if (forward) {
        if (translateX < 400 && translateY < 400) {
			translateX += (deltaTimeSeconds / 5 * 400);
			translateY += (deltaTimeSeconds / 5 * 200);
		} else {
            translateX = 400;
			translateY = 200;
			forward = false;
		}
    } else {
		if (translateX > 0 && translateY > 0) {
			translateX -= (deltaTimeSeconds / 5 * 400);
			translateY -= (deltaTimeSeconds / 5 * 200);
		} else {
			translateX = 0;
			translateY = 0;
			forward = true;

        }
    }
    modelMatrix *= transform2D::Translate(translateX, translateY);
    // TODO(student): Create animations by multiplying the current
    // transform matrix with the matrices you just implemented.
    // Remember, the last matrix in the chain will take effect first!

    RenderMesh2D(meshes["square1"], shaders["VertexColor"], modelMatrix);

    if (forward1) {
        if (scaleX < 2 && scaleY > 0.5) {
            scaleX += (deltaTimeSeconds / 2 * 1);
            scaleY -= (deltaTimeSeconds / 2 * 0.5);
        }
        else {
            scaleX = 2;
            scaleY = 0.5;
            forward1 = false;
        }
    } else {
        if (scaleX > 1 && scaleY < 1) {
            scaleX -= (deltaTimeSeconds / 2 * 1);
            scaleY += (deltaTimeSeconds / 2 * 0.5);
        }
        else {
            scaleX = 1;
            scaleY = 1;
            forward1 = true;
        }
    }
    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(300, 100);
    modelMatrix *= transform2D::Translate(cx, cy);
    modelMatrix *= transform2D::Scale(scaleX, scaleY);
    modelMatrix *= transform2D::Translate(-1 * cx, -1 * cy);
    
    // TODO(student): Create animations by multiplying the current
    // transform matrix with the matrices you just implemented
    // Remember, the last matrix in the chain will take effect first!

    RenderMesh2D(meshes["square2"], shaders["VertexColor"], modelMatrix);

	angularStep += (deltaTimeSeconds / 3 * 2 * M_PI);
    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(100, 200);
    modelMatrix *= transform2D::Translate(cx, cy);
    modelMatrix *= transform2D::Rotate(angularStep);
    modelMatrix *= transform2D::Translate(-1 * cx, -1 * cy);
    // TODO(student): Create animations by multiplying the current
    // transform matrix with the matrices you just implemented
    // Remember, the last matrix in the chain will take effect first!

    RenderMesh2D(meshes["square3"], shaders["VertexColor"], modelMatrix);

    // bonus
    angularStep1 += (deltaTimeSeconds / 8 * 2 * M_PI);
    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(bon1X, bon1Y);
    modelMatrix *= transform2D::Translate(cx, cy);
    modelMatrix *= transform2D::Rotate(angularStep1);
    modelMatrix *= transform2D::Translate(-1 * cx, -1 * cy);
    RenderMesh2D(meshes["bonus1"], shaders["VertexColor"], modelMatrix);

    angularStep2 += (deltaTimeSeconds / 5 * 2 * M_PI);
    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(bon2X, bon2Y);
    modelMatrix *= transform2D::Translate(cx + bon1X - bon2X, cy + bon1Y - bon2Y);
    modelMatrix *= transform2D::Rotate(angularStep2);
    modelMatrix *= transform2D::Translate(-1 * (cx + bon1X - bon2X), -1 * (cy + bon1Y - bon2Y));
    RenderMesh2D(meshes["bonus2"], shaders["VertexColor"], modelMatrix);

    angularStep3 += (deltaTimeSeconds / 3 * 2 * M_PI);
    modelMatrix *= transform2D::Translate(cx, cy);
    modelMatrix *= transform2D::Rotate(angularStep3);
    modelMatrix *= transform2D::Translate(-1 * (cx + bon2X - bon3X), -1 * (cy + bon2Y - bon3Y));
    RenderMesh2D(meshes["bonus3"], shaders["VertexColor"], modelMatrix);
}


void Lab3::FrameEnd()
{
}


/*
 *  These are callback functions. To find more about callbacks and
 *  how they behave, see `input_controller.h`.
 */


void Lab3::OnInputUpdate(float deltaTime, int mods)
{
}


void Lab3::OnKeyPress(int key, int mods)
{
    // Add key press event
}


void Lab3::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Lab3::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event
}


void Lab3::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
}


void Lab3::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}


void Lab3::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Lab3::OnWindowResize(int width, int height)
{
}
