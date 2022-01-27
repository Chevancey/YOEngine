#include <iostream>
#include <chrono>
#include <filesystem>

//GLEW
#include <GL/glew.h>

//GLFW
#include <GLFW/glfw3.h>

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>

//SOIL
#include <SOIL2/SOIL2.h>

//ASSIMP
#include<assimp/Importer.hpp>
#include<assimp/scene.h>
#include<assimp/postprocess.h>

//Shader and necessary header files
#include "Scene.h"
#include "Shader.h"
#include "Camera.h"
#include "Model.h"
//#include "Lamp.h"
#include "Window.h"
//#include "ShadowMap.h"
//#include "ShadowCubeMap.h"
#include "DirLight.h"
#include "PointLight.h"
#include "SpotLight.h"
#include "SoundDevice.h"
#include "SoundEffect.h"
#include "SoundSource.h"
#include "SoundTrack.h"
#include "Inputs.h"
#include "Skybox.h"
#include "SphereCollider.h"
#include "CollisionCheck.h"


void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);
void MouseCallback(GLFWwindow* window, double xPos, double yPos);
void DoMovement(double deltaTime, Inputs& input);

Camera camera(glm::vec3(10.0f, 7.0f, 50.0f));

// Window dimensions
const GLuint WIDTH = 1536, HEIGHT = 864;
int SCREEN_WIDTH, SCREEN_HEIGHT;

//Camera and inputs variables set up
GLfloat lastX = WIDTH;
GLfloat lastY = HEIGHT;
bool keys[1024];
bool firstMouse = true;

double deltaTime = 0.0f;
double lastFrame = 0.0f;
double finalTime = 0.0f;
int FPS = 0.0f;

//Switch between light types (and shadows)
bool isSun = false;

//Point light being placed?
bool isPlaced = false;

// day/night int
int timeForward = 0;
int timeSolstice = 0;

int main()
{
	// boot up time (uncoment this as well as the results before the while loop if you want the time)
	//std::chrono::steady_clock::time_point time1 = std::chrono::high_resolution_clock::now();

	//Window windowOne("Yo Game Engine", 1536, 864);
	Window windowOne("Yo Game Engine", 1536, 864);
	Inputs input(windowOne, camera);
	////KeyInput input(std::vector<int>(1,2));
	////input.setupKeyInputs(windowOne);
	//Inputs input(windowOne, camera);
	//glfwSetKeyCallback(windowOne.windowDef, KeyCallback);
	glfwSetCursorPosCallback(windowOne.windowDef, MouseCallback);

	//---------------------------------------------------------------
	
	// Creating the lamp shader program (box)
	//Shader lampShader("lamp.vs", "lamp.frag");
	// Creating the model shader Programs
	Shader shader("model.vs", "model.frag");
	//shader
	Shader skyboxShader("skybox.vs", "skybox.frag");
	// Creating the shadow shader Programs
	Shader shadow("shadow.vs", "shadow.frag");
	//shadow program shadowCube shader program
	Shader shadowCube("shadowCube.vs", "shadowCube.frag", "shadowCube.geom");

	DirLight dirLight(true, true);
	PointLight pointLight(true, true);
	PointLight pointLight2(false, true);
	PointLight pointLight3(false, true);

	SpotLight spotLight;
	SpotLight spotLight2;

	SetScene sceneOne;
	Skybox skybox("res/skyboxes/night", ".jpg", skyboxShader);

	// Setting necessary game loop variables
	
	//day / night values
	float xSun = 0.0f;
	float ySun = 0.0f;
	float zSun = 0.0f;

	float time = 0.0f;
	float timeS = 0.0f;

	// Switch light toggle
	bool tPressed = false;

	//Switch light toggle
	bool rPressed = false;
	
	// poly and line
	bool fPressed = false;

	glm::vec3 pointLightPositions = glm::vec3(22.0f, 3.25f, 17.0f);

	float carPostition = -80;

	float a = 0.0f;

	SoundDevice::Init();
	SoundDevice::get()->SetAttunation(AL_EXPONENT_DISTANCE_CLAMPED);
	// Sound Track
	SoundTrack mySoundTrack("res/sound/forest.wav");
	mySoundTrack.Play();
	//mySoundTrack.SetLooping(true);
	// Sound Effects
	uint32_t sound1 = SoundEffect::get()->addSoundEffect("res/sound/car.wav");
	uint32_t sound2 = SoundEffect::get()->addSoundEffect("res/sound/chicken.wav");

	SoundSource car1Sound;
	car1Sound.Play(sound1);
	car1Sound.SetLooping(true);

	SoundSource car2Sound;
	car2Sound.Play(sound1);
	car2Sound.SetLooping(true);

	SoundSource chickenSound;
	chickenSound.Play(sound2);
	chickenSound.SetLooping(true);
	SphereCollider cameraCollider;
	SphereCollider paintingCollider;
	// Game loop
	while (!windowOne.closed())
	{

		SoundDevice::get()->setPosition(camera.GetPosition());
		SoundDevice::get()->SetOrientation(camera.GetFront(), camera.GetUp());
		SoundDevice::get()->Update();

		mySoundTrack.UpdateBufferStream();

		double initialTime = glfwGetTime();
		deltaTime = initialTime - finalTime;

		DoMovement(deltaTime, input);
		//camera.MouseMovement(input.xOffset, input.yOffset, true);

		//int present = glfwJoystickPresent(GLFW_JOYSTICK_1);
		//std::cout << present << std::endl;

		windowOne.Clear(0.53f,0.81f,0.92f);

		// Day/night calculations
		xSun = 1.0f * sin(time);
		ySun = 1.0f * cos(time);
		zSun = 1.0f * -sin(timeS);
		//time += 0.15f * deltaTime;
		// time
		if (timeForward == 1) {
			time += 0.75f * deltaTime;
		}
		else if (timeForward == -1) {
			time -= 0.75f * deltaTime;
		}
		else 
		{
			time = time;
		}

		// light direction
		if (timeSolstice == 1) {
			timeS += 0.75f * deltaTime;
		}
		else if (timeSolstice == -1) {
			timeS -= 0.75f * deltaTime;
		}
		else
		{
			timeS = timeS;
		}
		
		// point light positions
		glm::vec3 lightPos = glm::vec3(xSun, ySun, zSun);

		// switch light handling
		bool tCurrentlyPressed = glfwGetKey(windowOne.windowDef, GLFW_KEY_T) == GLFW_PRESS;

		bool rCurrentlyPressed = glfwGetKey(windowOne.windowDef, GLFW_KEY_R) == GLFW_PRESS;

		// on and off torch system, as if it was not done this way it would have caused flickering
		if (!tPressed && tCurrentlyPressed)
		{ 
			isSun = !isSun;
		}
		tPressed = tCurrentlyPressed;

		if (!rPressed && rCurrentlyPressed)
		{
			isPlaced = !isPlaced;
		}
		rPressed = rCurrentlyPressed;

		if (isPlaced)
		{
			pointLightPositions = glm::vec3(camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
		}
		
		cameraCollider.center = glm::vec3(camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
		if (ColliderCheck::get()->SphereToSphere(&cameraCollider, &paintingCollider))
		{
			std::cout << "IT WORRRKKKS" << std::endl;
		}

		// Draw to depth shader _____________________________________________________________________________
		//seting up necessary passes to the shadow shaderand them then drawing the scene to the shadow shader

		dirLight.ShadowRender(lightPos, shadow);
		sceneOne.DisplayScene(shadow);
		//-------------------------------------------------------------------------------------------------------
		pointLight.ShadowRender(pointLightPositions, shadowCube);
		sceneOne.DisplayScene(shadowCube);
		// Draw to normal shader ____________________________________________________________________________

		windowOne.ResetViewport();
		windowOne.SetMatrices(shader, skyboxShader, camera);

		a += 0.01f;

		if (isSun) 
		{

			dirLight.state(true);
			dirLight.setPosition(lightPos);
			dirLight.lamp();
			dirLight.draw();
			dirLight.ModelShadowRender(lightPos, shader);

			pointLight.state(false);
			pointLight.draw();

			pointLight2.state(false);
			pointLight2.draw();

			pointLight3.state(false);
			pointLight3.draw();

		}
		else if (!isSun)
		{

			dirLight.state(false);
			dirLight.draw();

			pointLight.state(true);
			pointLight.setPosition(pointLightPositions);
			pointLight.setScale(a);
			pointLight.lamp();
			pointLight.draw();

			pointLight2.state(true);
			pointLight2.setPosition(pointLightPositions + glm::vec3(-20.0f, 0.0f, 0.0f));
			pointLight2.setScale(a);
			pointLight2.lamp();
			pointLight2.draw();

			pointLight3.state(true);
			pointLight3.setPosition(pointLightPositions + glm::vec3(20.0f, 0.0f, 0.0f));
			pointLight3.setScale(a);
			pointLight3.lamp();
			pointLight3.draw();

			pointLight.ModelShadowRender(pointLightPositions, shader, 0);
		}
		//pointLight2.print();
		//spotLight2.print();


		carPostition += 15.0f * deltaTime;
		if (carPostition > 125.0f) 
		{
			carPostition = -125.0f;
		}


		sceneOne.carModel->setPosition(glm::vec3(carPostition,0.2f,24.0f));
		sceneOne.carModel->setRotation(glm::vec3(0.0f, 1.57079632679f, 0.0f));
		sceneOne.carModel->setScale(glm::vec3(1.5f, 1.5f, 1.5f));

		car1Sound.setPosition(glm::vec3(carPostition, 0.2f, 24.0f));
		car1Sound.Update();
		
		spotLight.state(true);
		spotLight.setPosition(glm::vec3(carPostition, 5.0f, 24.0f));
		spotLight.setDirection(glm::vec3(1.0f, -0.5f, 0.0f));
		spotLight.lamp();
		spotLight.draw();
		


		sceneOne.carModel2->setPosition(glm::vec3(-carPostition, 0.2f, 32.0f));
		sceneOne.carModel2->setRotation(glm::vec3(0.0f, -1.57079632679f, 0.0f));
		sceneOne.carModel2->setScale(glm::vec3(1.5f, 1.5f, 1.5f));

		car2Sound.setPosition(glm::vec3(-carPostition, 10.0f, 32.0f));
		car2Sound.Update();

		spotLight2.state(true);
		spotLight2.setPosition(glm::vec3(-carPostition, 5.0f, 32.0f));
		spotLight2.setDirection(glm::vec3(-1.0f, -0.5f, 0.0f));
		spotLight2.lamp();
		spotLight2.draw();


		chickenSound.setPosition(sceneOne.chickenModel->getPosition());
		chickenSound.Update();

		//finaly, we render the scene as normal!
		sceneOne.DisplayScene(shader);
		skybox.Draw(skyboxShader, camera, windowOne.getHeight(), windowOne.getWidth());
		//---------------------------------------------------------------------------------

		// time elapsed
		finalTime = initialTime;
		// Swap the screen buffers
		//glfwSwapBuffers(windowOne.windowDef);
		if (input.keys[GLFW_KEY_ESCAPE]) 
		{
			windowOne.Close();
		}
		windowOne.Update();
	}

	// safely closes GLFW window
	glfwTerminate();
	return 1;
}

void DoMovement(double deltaTime, Inputs &input)
{
	// Key movement processed
	if (input.keys[GLFW_KEY_W])
	{
		camera.ProcessKeyboard(FORWARD, deltaTime);
	}

	if (input.keys[GLFW_KEY_S])
	{
		camera.ProcessKeyboard(BACKWARD, deltaTime);
	}

	if (input.keys[GLFW_KEY_A])
	{
		camera.ProcessKeyboard(LEFT, deltaTime);
	}

	if (input.keys[GLFW_KEY_D])
	{
		camera.ProcessKeyboard(RIGHT, deltaTime);
	}

	if (input.keys[GLFW_KEY_SPACE])
	{
		camera.ProcessKeyboard(UP, deltaTime);
	}

	if (input.keys[GLFW_KEY_LEFT_SHIFT])
	{
		camera.ProcessKeyboard(DOWN, deltaTime);
	}

	if (input.keys[GLFW_KEY_F])
	{
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	}
	else 
	{
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}

	if (input.keys[GLFW_KEY_RIGHT])
	{
		timeForward = 1;
	}
	else if (input.keys[GLFW_KEY_LEFT])
	{
		timeForward = -1;
	}
	else 
	{
		timeForward = 0;
	}

	if (input.keys[GLFW_KEY_UP])
	{
		timeSolstice = 1;
	}
	else if (input.keys[GLFW_KEY_DOWN])
	{
		timeSolstice = -1;
	}
	else
	{
		timeSolstice = 0;
	}
}

//void KeyCallback(GLFWwindow *window, int key, int scancode, int action, int mode)
//{
//	if (GLFW_KEY_ESCAPE == key && GLFW_PRESS == action)
//	{
//		glfwSetWindowShouldClose(window, GL_TRUE);
//	}
//	// all available keys are assigned
//	if (key >= 0 && key < 1024)
//	{
//		if (action == GLFW_PRESS)
//		{
//			keys[key] = true;
//		}
//		if (action == GLFW_RELEASE)
//		{
//			keys[key] = false;
//		}
//	}
//}

void MouseCallback(GLFWwindow* window, double xPos, double yPos)
{
	// mouse inputs captured
	if (firstMouse)
	{
		lastX = xPos;
		lastY = yPos;
		firstMouse = false;
	}
	GLfloat xOffset = xPos - lastX;
	GLfloat yOffset = lastY - yPos;

	lastX = xPos;
	lastY = yPos;

	camera.MouseMovement(xOffset, yOffset, true);
}