#pragma once
#include <iostream>

// GLEW
#include <GL/glew.h>

// GLFW
#include <GLFW/glfw3.h>

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Shader.h"


class ShadowMap
{
public:

	void ShadowConfig();

	void ShadowRender(glm::vec3 lightPos, Shader &shaderProgram);

	void ModelShadowRender(glm::vec3 lightPos, Shader &shaderProgram);

private:

	const unsigned int SHADOW_WIDTH = 2048, SHADOW_HEIGHT = 2048;

	unsigned int depthMapFBO;

	unsigned int depthMap;

	glm::mat4 lightProjection, lightView;

	glm::mat4 lightSpaceMatrix;

	glm::mat4 LightMatSetup(glm::vec3 lightPos);

};