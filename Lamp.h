#pragma once
#include <GL/glew.h>

// GLFW
#include <GLFW/glfw3.h>

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Shader.h"

class Lamp
{
public:

	void LampConfig();

	void DrawLamp(Shader &shaderProgram, glm::vec3 lightPos, glm::mat4 viewMat, glm::mat4 projectionMat);

private:

	GLuint VBO;

	GLuint boxVAO;

	GLuint lightVAO;

};

