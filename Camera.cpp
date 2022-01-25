#pragma once

#include <vector>

// GLEW
#include <GL/glew.h>

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Camera.h"

//enum for movement vectors

	// setting and Using the camera function paramters
Camera::Camera(glm::vec3 position, glm::vec3 up, GLfloat yaw, GLfloat pitch) :
		front(glm::vec3(0.0f, 0.0f, -1.0f)), movementSpeed(SPEED), mouseSens(SENS), zoom(ZOOM)
{
	this->position = position;
	this->worldUp = up;
	this->yaw = yaw;
	this->pitch = pitch;
	this->UpdateCameraVectors();
}

Camera::Camera(GLfloat posX, GLfloat posY, GLfloat posZ, GLfloat upX, GLfloat upY, GLfloat upZ, GLfloat yaw, GLfloat pitch) :
		front(glm::vec3(0.0f, 0.0f, -1.0f)), movementSpeed(SPEED), mouseSens(SENS), zoom(ZOOM)
{
	this->position = glm::vec3(posX, posY, posZ);
	this->worldUp = glm::vec3(upX, upY, upZ);
	this->yaw = yaw;
	this->pitch = pitch;
	this->UpdateCameraVectors();
}
	// returning glm view matrix
glm::mat4 Camera::GetViewMatrix()
{
	return glm::lookAt(this->position, this->position + this->front, this->up);
}

void Camera::ProcessKeyboard(CameraMovement direction, GLfloat deltaTime)
{
	// setting the enum to the direction
	GLfloat velocity = this->movementSpeed * deltaTime;
	if (FORWARD == direction)
	{
		this->position += this->front * velocity;
	}
	if (BACKWARD == direction)
	{
		this->position -= this->front * velocity;
	}
	if (LEFT == direction)
	{
		this->position -= this->right * velocity;
	}
	if (RIGHT == direction)
	{
		this->position += this->right * velocity;
	}
	if (UP == direction)
	{
		this->position += this->worldUp * velocity;
	}
	if (DOWN == direction)
	{
		this->position -= this->worldUp * velocity;
	}
}

void Camera::MouseMovement(GLfloat xOffset, GLfloat yOffset, GLboolean isPitch)
{
	// GLFW mouse inputs calculations
	xOffset *= this->mouseSens;
	yOffset *= this->mouseSens;
	this->yaw += xOffset;
	this->pitch += yOffset;

	if (isPitch)
	{
		if (this->pitch > 89.0f)
		{
				this->pitch = 89.0f;
		}

		if (this->pitch < -89.0f)
		{
			this->pitch = -89.0f;
		}

	}

	this->UpdateCameraVectors();
}
	// get camera position
glm::vec3 Camera::GetPosition()
{
	return this->position;
}
	//get front normal vector of camera
glm::vec3 Camera::GetFront() {

	return this->front;

}

glm::vec3 Camera::GetUp() {

	return this->up;

}

void Camera::UpdateCameraVectors()
{
	// calculations for movement of the camera
	glm::vec3 front;
	front.x = cos(glm::radians(this->yaw)) * cos(glm::radians(this->pitch));
	front.y = sin(glm::radians(this->pitch));
	front.z = sin(glm::radians(this->yaw)) * cos(glm::radians(this->pitch));

	this->front = glm::normalize(front);
	// 90 degrees oposing the pointing direction the movement to the right/left.
	this->right = glm::normalize(glm::cross(this->front, this->worldUp));
	// 90 degrees oposing the pointing direction the movement to the up/down.
	this->up = glm::normalize(glm::cross(this->right, this->front));
	// this is calculated at the end as both right and front movement are needed.
}