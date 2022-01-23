#include <iostream>
#include <chrono>
#include <filesystem>

// GLEW
#include <GL/glew.h>

// GLFW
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
#include "Lamp.h"
#include "Window.h"
//#include "ShadowMap.h"
//#include "ShadowCubeMap.h"
#include "DirLight.h"
#include "PointLight.h"
#include "SoundDevice.h"
#include "SoundBuffer.h"
#include "SoundSource.h"


void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);
void MouseCallback(GLFWwindow* window, double xPos, double yPos);
void DoMovement();

Camera camera(glm::vec3(10.0f, 7.0f, 50.0f));

// Window dimensions
const GLuint WIDTH = 1920 / 1.25, HEIGHT = 1080 / 1.25;
int SCREEN_WIDTH, SCREEN_HEIGHT;


//Camera and inputs variables set up
GLfloat lastX = WIDTH / 2.0f;
GLfloat lastY = HEIGHT / 2.0f;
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

	Window windowOne("Yo Game Engine", 1920 / 1.25, 1080 / 1.25);
	//windowOne.InitWindow();

	glfwSetKeyCallback(windowOne.windowDef, KeyCallback);

	glfwSetCursorPosCallback(windowOne.windowDef, MouseCallback);

	//---------------------------------------------------------------
	
	// Creating the lamp shader program (box)
	//Shader lampShader("lamp.vs", "lamp.frag");
	// Creating the model shader Programs
	Shader shader("model.vs", "model.frag");
	//extern Shader shader;
	// Creating the shadow shader Programs
	Shader shadow("shadow.vs", "shadow.frag");
	//shadow program shadowCube shader program
	Shader shadowCube("shadowCube.vs", "shadowCube.frag", "shadowCube.geom");


	DirLight dirLight(true, true);
	PointLight pointLight(true, true);
	PointLight pointLight2(false, true);
	PointLight pointLight3(false, true);

	SetScene sceneOne;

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


	//boot up time (see more after start of main)
	//std::chrono::steady_clock::time_point time2 = std::chrono::high_resolution_clock::now();
	//std::chrono::milliseconds milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(time2 - time1);
	//std::cout << "Time taken: " << milliseconds.count() << std::endl;
	float a = 0.0f;

	SoundDevice* mySoundDevice = SoundDevice::get();

	uint32_t sound1 = SoundBuffer::get()->addSoundEffect("res/sound/forest.wav");
	uint32_t sound2 = SoundBuffer::get()->addSoundEffect("res/sound/cock.wav");

	SoundSource mySpeaker;
	//SoundSource mySpeaker2;

	mySpeaker.Play(sound1);
	//mySpeaker2.Play(sound2);

	std::cout << "got here";

	glm::mat4 projection = glm::perspective(45.0f, (GLfloat)WIDTH / (GLfloat)HEIGHT, 0.1f, 200.0f);
	// Game loop
	while (!glfwWindowShouldClose(windowOne.windowDef))
	{
		//handling deltaTime and fps.
		double initialTime = glfwGetTime();
		deltaTime = initialTime - finalTime;

		// uncomment this if you want to get the fps (this can differ if you have vsync on or not)
		//fps count 
		//double currentFrame = glfwGetTime();
		//FPS++;
		//if (currentFrame - lastFrame >= 1.0f) 
		//{
			//std::cout << ((float)FPS / (currentFrame - lastFrame)) / 1.0f << std::endl;
			//FPS = 0;
			//lastFrame = currentFrame;
		//}

		DoMovement();

		windowOne.Clear(0.53f,0.81f,0.92f);

		// Day/night calculations
		xSun = 1.0f * sin(time);
		ySun = 1.0f * cos(time);
		zSun = 1.0f * -sin(timeS);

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

		// Draw to depth shader _____________________________________________________________________________
		//seting up necessary passes to the shadow shaderand them then drawing the scene to the shadow shader

		dirLight.ShadowRender(lightPos, shadow);
		sceneOne.DisplayScene(shadow);
		//-------------------------------------------------------------------------------------------------------
		pointLight.ShadowRender(pointLightPositions, shadowCube);
		sceneOne.DisplayScene(shadowCube);
		// Draw to normal shader ____________________________________________________________________________

		windowOne.ResetViewport();

		// setting all necessary values in the shader.Program
		shader.Use();
		glm::mat4 view(1);
		view = camera.GetViewMatrix();

		GLint viewPosLoc = glGetUniformLocation(shader.Program, "viewPos");
		glUniform3f(viewPosLoc, camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);

		glUniformMatrix4fv(glGetUniformLocation(shader.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
		glUniformMatrix4fv(glGetUniformLocation(shader.Program, "view"), 1, GL_FALSE, glm::value_ptr(view));
		
		glUniform1f(glGetUniformLocation(shader.Program, "material.shininess"), 32.0f);
		
		//floorModel.renderObj(shader, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(5.0f, 5.0f, 5.0f), glm::vec3(0.0f, 0.0f, 0.0f));
		//Dir light
		
		a += 0.01f;

		if (isSun) 
		{

			dirLight.state(true);
			dirLight.setPosition(lightPos);
			dirLight.lamp();
			dirLight.draw();
			dirLight.ModelShadowRender(lightPos, shader);
			//shadowMap.ModelShadowRender(lightPos, shader);


			pointLight.state(false);
			pointLight.draw();

			pointLight2.state(false);
			pointLight2.draw();

			pointLight3.state(false);
			pointLight3.draw();

			// draw lamp for direction light
			//lamp.DrawLamp(lampShader, 30.0f * (lightPos), view, projection);
		}
		else if (!isSun)
		{

			dirLight.state(false);
			dirLight.draw();
			////dirLight.dirLight(shader, false, false);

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

			//pointLight.showCount();
			pointLight.ModelShadowRender(pointLightPositions, shader, 0);
			//pointLight2.ModelShadowRender(pointLightPositions + glm::vec3(20.0f, 0.0f, 0.0f), shader, 0);
			//shadowCubeMap2.ModelShadowRender(pointLightPositions + glm::vec3(20.0f, 0.0f, 0.0f), shader, 1);
			//sceneOne.barnModel->Draw
			// draw lamp for position light
			//lamp.DrawLamp(lampShader, pointLightPositions, view, projection);
		}
		//dirLight.print();

		carPostition += 15.0f * deltaTime;
		if (carPostition > 125.0f) 
		{
			carPostition = -125.0f;
		}


		sceneOne.carModel->setPosition(glm::vec3(carPostition,0.2f,24.0f));
		sceneOne.carModel->setRotation(glm::vec3(0.0f, 1.57079632679f,0.0f));
		sceneOne.carModel->setScale(glm::vec3(1.5f, 1.5f, 1.5f));

		//sceneOne.carModel2->draw(shader);
		sceneOne.carModel2->setPosition(glm::vec3(-carPostition, 0.2f, 32.0f));
		sceneOne.carModel2->setRotation(glm::vec3(0.0f, -1.57079632679f, 0.0f));
		sceneOne.carModel2->setScale(glm::vec3(1.5f, 1.5f, 1.5f));


		//shadowMap.ModelShadowRender(lightPos, shader);
		//shadowCubeMap.ModelShadowRender(pointLightPositions, shader);
		// binding the shadow and shadowCube textures (cube) and necessary values to the model shader to calculate the shadows [0,1]

		//finaly, we render the scene as normal!
		sceneOne.DisplayScene(shader);
		//light.printLightCount();
		
		//a = std::filesystem::directory_iterator
		//---------------------------------------------------------------------------------

		// time elapsed
		finalTime = initialTime;
		// Swap the screen buffers
		//glfwSwapBuffers(windowOne.windowDef);
		windowOne.Update();
	}
	// safely closes GLFW window
	
	glfwTerminate();
	return 1;
}

void DoMovement()
{
	// Key movement processed
	if (keys[GLFW_KEY_W])
	{
		camera.ProcessKeyboard(FORWARD, deltaTime);
	}

	if (keys[GLFW_KEY_S])
	{
		camera.ProcessKeyboard(BACKWARD, deltaTime);
	}

	if (keys[GLFW_KEY_A])
	{
		camera.ProcessKeyboard(LEFT, deltaTime);
	}

	if (keys[GLFW_KEY_D])
	{
		camera.ProcessKeyboard(RIGHT, deltaTime);
	}

	if (keys[GLFW_KEY_SPACE])
	{
		camera.ProcessKeyboard(UP, deltaTime);
	}

	if (keys[GLFW_KEY_LEFT_SHIFT])
	{
		camera.ProcessKeyboard(DOWN, deltaTime);
	}

	if (keys[GLFW_KEY_F])
	{
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	}
	else 
	{
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}

	if (keys[GLFW_KEY_RIGHT])
	{
		timeForward = 1;
	}
	else if (keys[GLFW_KEY_LEFT])
	{
		timeForward = -1;
	}
	else 
	{
		timeForward = 0;
	}

	if (keys[GLFW_KEY_UP])
	{
		timeSolstice = 1;
	}
	else if (keys[GLFW_KEY_DOWN])
	{
		timeSolstice = -1;
	}
	else
	{
		timeSolstice = 0;
	}
}

void KeyCallback(GLFWwindow *window, int key, int scancode, int action, int mode)
{
	if (GLFW_KEY_ESCAPE == key && GLFW_PRESS == action)
	{
		glfwSetWindowShouldClose(window, GL_TRUE);
	}
	// all available keys are assigned
	if (key >= 0 && key < 1024)
	{
		if (action == GLFW_PRESS)
		{
			keys[key] = true;
		}
		if (action == GLFW_RELEASE)
		{
			keys[key] = false;
		}
	}
}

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