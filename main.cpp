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

//Necessary header files
#include "YoGameEngine.h"

void MouseCallback(GLFWwindow* window, double xPos, double yPos);
void DoMovement(double deltaTime, Inputs& input);

Camera camera(glm::vec3(10.0f, 7.0f, 50.0f));

// Window dimensions
const GLuint WIDTH = 1536, HEIGHT = 864;
int SCREEN_WIDTH, SCREEN_HEIGHT;

//Camera and inputs variables set up
GLfloat lastX = WIDTH;
GLfloat lastY = HEIGHT;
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
	// Game Engine ===========================================================

	Window window("Yo Game Engine", 1536, 864);
	Inputs input(window, camera);
	glfwSetCursorPosCallback(window.windowDef, MouseCallback);
	Shader shader("model.vs", "model.frag");
	Shader skyboxShader("skybox.vs", "skybox.frag");
	Shader shadow("shadow.vs", "shadow.frag");								
	Shader shadowCube("shadowCube.vs", "shadowCube.frag", "shadowCube.geom");
	SetScene scene;
	SoundDevice::Init();
	SoundDevice::get()->SetAttunation(AL_EXPONENT_DISTANCE_CLAMPED);

	// Game  ================================================================
	// Lights ---------------------------------------------------------------
	DirLight dirLight(true, true);
	PointLight pointLight(true, true);
	PointLight pointLight2(false, true);
	PointLight pointLight3(false, true);

	SpotLight spotLight;
	SpotLight spotLight2;
	SpotLight streetlightLight1;

	Skybox skybox1("res/skyboxes/night", ".jpg", skyboxShader);
	Skybox skybox2("res/skyboxes/green", ".png", skyboxShader);
	// Game Sound specification ---------------------------------------------
	// Sound Track
	SoundTrack mySoundTrack("res/sound/forest.wav");
	mySoundTrack.Play();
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

	// Collisions -----------------------------------------------------------
	SphereCollider cameraCollider;
	SphereCollider paintingCollider;

	// Setting necessary game loop variables --------------------------------
	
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

	glm::vec3 dirLightPosition = glm::vec3(0.0f, 1.0f, 0.0f);
	glm::vec3 pointLightPositions = glm::vec3(22.0f, 3.25f, 17.0f);

	float carPostition = -80;

	float a = 0.0f;
	int sceneID = 1;

	// Game loop ===========================================================
	while (!window.closed())
	{
		// Delta time ------------------------------------------------------
		double initialTime = glfwGetTime();
		deltaTime = initialTime - finalTime;
		const GLuint WIDTH = window.getWidth(), HEIGHT = window.getHeight();

		// Clear -----------------------------------------------------------
		window.Clear(0.53f,0.81f,0.92f);

		// Shadows ---------------------------------------------------------
		dirLight.ShadowRender(dirLightPosition, shadow);
		scene.DisplayScene(shadow, 1);
		pointLight.ShadowRender(pointLightPositions, shadowCube);
		scene.DisplayScene(shadowCube, 1);

		//Sound -----------------------------------------------------------
		SoundDevice::get()->setPosition(camera.GetPosition());
		SoundDevice::get()->SetOrientation(camera.GetFront(), camera.GetUp());
		SoundDevice::get()->Update();

		// Skybox ---------------------------------------------------------
		window.ResetViewport();
		window.SetMatrices(shader, skyboxShader, camera);

		// Movement
		DoMovement(deltaTime, input);
		
		
		// Day/night calculations
		xSun = 1.0f * sin(time);
		ySun = 1.0f * cos(time);
		zSun = 1.0f * -sin(timeS);
		time += 0.15f * deltaTime;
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
		dirLightPosition = glm::vec3(xSun, ySun, zSun);

		// switch light handling
		bool tCurrentlyPressed = glfwGetKey(window.windowDef, GLFW_KEY_T) == GLFW_PRESS;

		bool rCurrentlyPressed = glfwGetKey(window.windowDef, GLFW_KEY_R) == GLFW_PRESS;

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
		paintingCollider.center = glm::vec3(glm::vec3(scene.paintingModel->getPosition().x, scene.paintingModel->getPosition().y, (scene.paintingModel->getPosition().z) - 1.0f));
		
		if (sceneID == 1)
		{
			mySoundTrack.UpdateBufferStream();

			if (ColliderCheck::get()->SphereToSphere(&cameraCollider, &paintingCollider))
			{
				std::cout << "Sphere to Sphere" << std::endl;
				sceneID = 2;
			}

			for (int i = -4; i < 7; i++)
			{
				streetlightLight1.draw();
				streetlightLight1.setPosition(scene.streetlightModel->getPosition() + glm::vec3(0.0f, 20.0f, 0.0f));
				streetlightLight1.lamp();
			}

			a += 0.01f;

			if (isSun)
			{
				dirLight.state(true);
				dirLight.setPosition(dirLightPosition);
				dirLight.lamp();
				dirLight.draw();
				dirLight.ModelShadowRender(dirLightPosition, shader);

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

			carPostition += 15.0f * deltaTime;
			if (carPostition > 125.0f)
			{
				carPostition = -125.0f;
			}

			scene.carModel->setPosition(glm::vec3(carPostition, 0.2f, 24.0f));
			scene.carModel->setRotation(glm::vec3(0.0f, 1.57079632679f, 0.0f));
			scene.carModel->setScale(glm::vec3(1.5f, 1.5f, 1.5f));

			car1Sound.setPosition(glm::vec3(carPostition, 0.2f, 24.0f));
			car1Sound.Update();

			spotLight.state(true);
			spotLight.setPosition(glm::vec3(carPostition, 5.0f, 24.0f));
			spotLight.setDirection(glm::vec3(1.0f, -0.5f, 0.0f));
			spotLight.lamp();
			spotLight.draw();



			scene.carModel2->setPosition(glm::vec3(-carPostition, 0.2f, 32.0f));
			scene.carModel2->setRotation(glm::vec3(0.0f, -1.57079632679f, 0.0f));
			scene.carModel2->setScale(glm::vec3(1.5f, 1.5f, 1.5f));

			car2Sound.setPosition(glm::vec3(-carPostition, 10.0f, 32.0f));
			car2Sound.Update();

			spotLight2.state(true);
			spotLight2.setPosition(glm::vec3(-carPostition, 5.0f, 32.0f));
			spotLight2.setDirection(glm::vec3(-1.0f, -0.5f, 0.0f));
			spotLight2.lamp();
			spotLight2.draw();


			chickenSound.setPosition(scene.chickenModel->getPosition());
			chickenSound.Update();
		}
		
		if(sceneID == 2) 
		{
			chickenSound.Stop();
			car1Sound.Stop();
			car2Sound.Stop();
			//scene.cityModel->draw(shader);
		}



		std::cout << sceneID << std::endl;
		//finaly, we render the scene as normal!
		scene.DisplayScene(shader, sceneID);

		if (sceneID == 1)
		{
			skybox1.Draw(skyboxShader, camera, window.getHeight(), window.getWidth());
		}

		if (sceneID == 2)
		{
			skybox2.Draw(skyboxShader, camera, window.getHeight(), window.getWidth());
		}

		//---------------------------------------------------------------------------------

		// time elapsed
		finalTime = initialTime;
		// Swap the screen buffers
		//glfwSwapBuffers(windowOne.windowDef);
		if (input.keys[GLFW_KEY_ESCAPE]) 
		{
			window.Close();
		}
		window.Update();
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