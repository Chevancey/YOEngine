#pragma once

#include <iostream>
#include <string>

//GLEW
#include <GL/glew.h>
#include <stb/stb_image.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>

#include "Shader.h"
#include "Camera.h"
#include "Window.h"

/// This is the skybox class, it is used to open 6 .png or .jpg to load for each sides of the skybox. 
/// There is then a special vertex shader and fragment shader to handle this as the ordenary one can not be use.
/// adresses to camera and window are neccesary for calculating the position and size of the skybox.

class Skybox 
{
public:

	Skybox(const char* path, const char* format, Shader& shader);
	~Skybox();
	void Draw(Shader& shader, Camera& camera, int widowWidth, int windowHeight);

private:

	unsigned int skyboxVAO, skyboxVBO, skyboxEBO;
	unsigned int cubemapTexture;
	unsigned int texture;

	GLfloat skyboxVertices[24] = {
	-1.0f, -1.0f,  1.0f,
	1.0f, -1.0f,  1.0f,
	1.0f, -1.0f, -1.0f,
	-1.0f, -1.0f, -1.0f,
	-1.0f,  1.0f,  1.0f,
	1.0f,  1.0f,  1.0f,
	1.0f,  1.0f, -1.0f,
	-1.0f,  1.0f, -1.0f
	};

	GLint skyboxIndices[36] =
	{
		// Right
		1, 2, 6,
		6, 5, 1,
		// Left
		0, 4, 7,
		7, 3, 0,
		// Top
		4, 5, 6,
		6, 7, 4,
		// Bottom
		0, 3, 2,
		2, 1, 0,
		// Back
		0, 1, 5,
		5, 4, 0,
		// Front
		3, 7, 6,
		6, 2, 3
	};
};