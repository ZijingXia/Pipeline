#include "window.h"
#include "core.h"
#include "maths.h"
#include "PipeLineState.h"
#include "mesh.h"
#include "Prim_Vertex.h"
#include "ScreenSpaceTriangle.h"
#include "ConstantBufferClass.h"
#include "Shader.h"
#include "Plane.h"
#include "Cube.h"

using namespace std;

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow)   // similar to main which was done previously
{
	// creates an instance object of win
	Window win;    

	// create an instance object of core
	Core core;    

	// deltaTime from Game Engineering Base
	GamesEngineeringBase::Timer tim;

	// Create instance of plane
	//Plane planeDraw;
	Cube cubeDraw;
	
	// Creates a window
	win.initialize("My Window", 1024, 1024); 


	//{CAMERA SETTINGS}
	//Start position for cam
	Vec3 cameraPos = Vec3(0.0f, 5.0f, 15.0f);


	// Initializes the Direct3D12 core engine with that window
	core.init(win.hwnd, 1024, 1024);           

	// Initialises the plane/cube/sphere
	cubeDraw.init(&core);
	
	// World matrix
	Matrix matrixWorld;

	float t = 0;
	float fieldOfView = 60.0f;


	//{MOUSE SETTINGS}
	float yaw = 0.0f;
	float pitch = 0.0f;

	while (true)
	{


		core.beginFrame();              // begins a new rendering frame

		win.processMessages();           // processes pending windows message

		if (win.keys[VK_ESCAPE] == 1)   // escape key closes the window
		{
			break;
		}

		// Cumulative time in seconds since last frame
		t += tim.dt();

		// needed for perspectiveProjection matrix
		float aspect = (float)win.width / (float)win.height;


		//{MOVEMENT CONTROLS}
		if (win.keys['W']) {
			fieldOfView -= 1;
		}
		if (win.keys['S']) {
			fieldOfView += 1;
		}
		

		//{MOUSE CONTROLS}



		float _near = 0.01f;
		float _far = 10000.0f;

		// Perspective Projection - aspect, fov, near, far
		Matrix p = p.perspectiveProjection(aspect, fieldOfView, _near, _far);

		// Camera orbit
		Vec3 from = Vec3(11 * cos(t), 5, 11 * sinf(t));

		// View Matrix - eye, target, up
		Matrix v = v.lookAtMatrix(from, Vec3(0, 0, 0), Vec3(0, 1, 0));

		// Combined view perspective
		Matrix vp = p.multiply(v);

		// Updates the GPU constant buffer and issues the draw call.
		// The CPU - side buffer is copied to the GPU constant buffer
		cubeDraw.draw(&core, matrixWorld, vp);

		// finished rendering
		core.finishFrame();             

	}
	// ensures GPU commands finish
	core.flushGraphicsQueue();         
	
	return 0;
}

