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
	DirLight dirLight(false, false);
	PointLight pointLight(true, true);
	PointLight pointLight2(false, true);
	PointLight pointLight3(false, true);

	SpotLight spotLight;
	SpotLight spotLight2;
	//SpotLight streetlightLight1;

	Skybox skybox1("res/skyboxes/night", ".jpg", skyboxShader);
	Skybox skybox2("res/skyboxes/green", ".png", skyboxShader);
	// Game Sound specification ---------------------------------------------
	// Sound Track
	SoundTrack mySoundTrack("res/sound/forest.wav");
	mySoundTrack.Play();
	// Sound Effects
	uint32_t sound1 = SoundEffect::get()->addSoundEffect("res/sound/car.wav");
	uint32_t sound2 = SoundEffect::get()->addSoundEffect("res/sound/chicken.wav");
	uint32_t sound3 = SoundEffect::get()->addSoundEffect("res/sound/chim-chiminy.wav");
	uint32_t sound4 = SoundEffect::get()->addSoundEffect("res/sound/clock-ticking.wav");


	SoundSource car1Sound;
	car1Sound.Play(sound1);
	car1Sound.SetLooping(true);

	SoundSource car2Sound;
	car2Sound.Play(sound1);
	car2Sound.SetLooping(true);

	SoundSource chickenSound;
	SoundSource chickenSound2;
	chickenSound.Play(sound2);
	chickenSound.SetLooping(true);
	chickenSound2.Play(sound3);
	chickenSound2.SetLooping(true);

	SoundSource clockSound;
	SoundSource clockSound2;
	clockSound.Play(sound4);
	clockSound.SetLooping(true);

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
	float chickenRotation = 0.0f;

	glm::vec3 dirLightPosition = glm::vec3(-20.0f, 1.0f, 0.0f);
	glm::vec3 pointLightPositions = glm::vec3(0.0f, 10.0f, 35.0f);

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
		scene.DisplayScene(shadow, sceneID);
		pointLight.ShadowRender(pointLightPositions, shadowCube);
		scene.DisplayScene(shadowCube, sceneID);

		//Sound -----------------------------------------------------------
		SoundDevice::get()->setPosition(camera.GetPosition());
		SoundDevice::get()->SetOrientation(camera.GetFront(), camera.GetUp());
		SoundDevice::get()->Update();
		chickenSound2.Pause();
		clockSound.Pause();

		// Skybox ---------------------------------------------------------
		window.ResetViewport();
		window.SetMatrices(shader, skyboxShader, camera);

		// Movement
		DoMovement(deltaTime, input);
		
		
		// Day/night calculations
		xSun = 1.0f * sin(time);
		ySun = 1.0f * cos(time);
		//zSun = 1.0f * -sin(timeS);
		time += 0.25f * deltaTime;

		dirLightPosition = glm::vec3(xSun, ySun, 0.0f);

		cameraCollider.center = glm::vec3(camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
		
		// Scene 1
		if (sceneID == 1)
		{
			paintingCollider.center = glm::vec3(glm::vec3(scene.paintingModel->getPosition().x, scene.paintingModel->getPosition().y, (scene.paintingModel->getPosition().z) - 1.0f));
			mySoundTrack.UpdateBufferStream();

			if (ColliderCheck::get()->SphereToSphere(&cameraCollider, &paintingCollider))
			{
				sceneID = 2;
			}

			//a += 0.01f;

			dirLight.state(false);
			dirLight.draw();

			pointLight.state(true);
			pointLight.setPosition(glm::vec3(pointLightPositions.x, pointLightPositions.y, pointLightPositions.z));
			pointLight.setScale(10.0f);
			//pointLight.lamp();
			pointLight.draw();

			pointLight2.state(true);
			pointLight2.setPosition(glm::vec3(pointLightPositions.x + 38.50f, pointLightPositions.y, pointLightPositions.z));
			pointLight2.setScale(10.0f);
			//pointLight2.lamp();
			pointLight2.draw();

			pointLight3.state(true);
			pointLight3.setPosition(glm::vec3(pointLightPositions.x + (38.50f * 2.0f), pointLightPositions.y, pointLightPositions.z));
			pointLight3.setScale(10.0f);
			//pointLight3.lamp();
			pointLight3.draw();

			pointLight.ModelShadowRender(pointLightPositions, shader, 0);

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
			//spotLight.lamp();
			spotLight.draw();


			scene.carModel2->setPosition(glm::vec3(-carPostition, 0.2f, 32.0f));
			scene.carModel2->setRotation(glm::vec3(0.0f, -1.57079632679f, 0.0f));
			scene.carModel2->setScale(glm::vec3(1.5f, 1.5f, 1.5f));

			car2Sound.setPosition(glm::vec3(-carPostition, 10.0f, 32.0f));
			car2Sound.Update();

			spotLight2.state(true);
			spotLight2.setPosition(glm::vec3(-carPostition, 5.0f, 32.0f));
			spotLight2.setDirection(glm::vec3(-1.0f, -0.5f, 0.0f));
			//spotLight2.lamp();
			spotLight2.draw();


			chickenSound.setPosition(scene.chickenModel->getPosition());
			chickenSound.Update();
		}

		// Scene 2
		if(sceneID == 2) 
		{
			chickenSound.Stop();
			car1Sound.Stop();
			car2Sound.Stop();

			pointLight.state(false);
			pointLight.draw();

			pointLight2.state(false);
			pointLight2.draw();

			pointLight3.state(false);
			pointLight3.draw();

			spotLight.state(false);
			spotLight.draw();

			spotLight2.state(false);
			spotLight2.draw();

			dirLight.state(true);
			dirLight.setPosition(dirLightPosition);
			dirLight.draw();
			dirLight.ModelShadowRender(dirLightPosition, shader);

			if (!chickenSound2.isPlaying())
			{
				chickenSound2.Resume();
			}

			chickenSound2.setPosition(scene.chickenModel->getPosition());
			chickenSound2.Update();
			
			scene.chickenModel->draw(shader);
			scene.chickenModel->setPosition(glm::vec3(8.0f, 105.0f, -35.0f));
			paintingCollider.center = glm::vec3(8.0f, 100.0f, -35.0f);
			paintingCollider.radious = 5.0f;

			if (ColliderCheck::get()->SphereToSphere(&cameraCollider, &paintingCollider))
			{
				sceneID = 3;
			}
		}

		// Scene 3
		if (sceneID == 3)
		{
			dirLight.state(true);
			dirLight.setPosition(dirLightPosition);
			dirLight.draw();
			//dirLight.lamp();
			dirLight.ModelShadowRender(dirLightPosition, shader);

			chickenRotation += 0.1f;
			chickenSound2.Stop();
			
			scene.chickenModel->setPosition(glm::vec3(-1.4f, 10.2f, -8.0f));
			scene.chickenModel->setRotation(glm::vec3(0.0f, 3.14f, chickenRotation));
			paintingCollider.center = glm::vec3(-1.4f, 10.2f, -8.0f);
			paintingCollider.radious = 2.0f;
			clockSound.Resume();


			if (ColliderCheck::get()->SphereToSphere(&cameraCollider, &paintingCollider))
			{
				clockSound.Stop();
				scene.chickenModel->setRotation(glm::vec3(0.0f, 0.0f, 0.0f));
				sceneID = 1;
			}
		}

		//finaly, we render the scene as normal!
		scene.DisplayScene(shader, sceneID);


		// Skybox is after scene is drawn for the sake of depth being at (z = 1.0)
		if (sceneID == 1)
		{
			skybox1.Draw(skyboxShader, camera, window.getHeight(), window.getWidth());
		}

		if (sceneID == 2 || sceneID == 3)
		{
			skybox2.Draw(skyboxShader, camera, window.getHeight(), window.getWidth());
		}
		//sceneID = 3;
		//---------------------------------------------------------------------------------

		// quite Window on Key escape
		if (input.keys[GLFW_KEY_ESCAPE]) 
		{
			window.Close();
		}
		//get frame time
		finalTime = initialTime;
		//update window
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