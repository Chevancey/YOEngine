#pragma once

#include <vector>

// GLEW
#include <GL/glew.h>

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

//enum for movement vectors
enum CameraMovement
{
	FORWARD,
	BACKWARD,
	LEFT,
	RIGHT,
	UP,
	DOWN
};

const GLfloat YAW = -90.0f;
const GLfloat PITCH = 0.0f;
const GLfloat SPEED = 15.0f;
const GLfloat SENS = 0.25f;
const GLfloat ZOOM = 45.0f;

///This class is responsible for handling the camera. It contains all values necessary to move the camera as well as functions to calibrate them. 
///It also contains functions which enables the user to use key inputs in any fashion to move it (see fun ProcessKeyboard and MouseMovement).

class Camera
{
public:
	// setting and Using the camera function paramters
	Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), GLfloat yaw = YAW, GLfloat pitch = PITCH);

	Camera(GLfloat posX, GLfloat posY, GLfloat posZ, GLfloat upX, GLfloat upY, GLfloat upZ, GLfloat yaw, GLfloat pitch);

	// returning glm view matrix
	glm::mat4 GetViewMatrix();

	void ProcessKeyboard(CameraMovement direction, GLfloat deltaTime);

	void MouseMovement(GLfloat xOffset, GLfloat yOffset, GLboolean isPitch = true);

	// get camera position
	glm::vec3 GetPosition();

	//get front normal vector of camera
	glm::vec3 GetFront();
	glm::vec3 GetUp();

private:
	// setting variables in private
	glm::vec3 position;
	glm::vec3 front;
	glm::vec3 up;
	glm::vec3 right;
	glm::vec3 worldUp;

	GLfloat yaw;
	GLfloat pitch;

	GLfloat mouseSens;
	GLfloat movementSpeed;
	GLfloat zoom;

	void UpdateCameraVectors();
};

