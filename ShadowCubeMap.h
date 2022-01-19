#pragma once
#include <iostream>
#include <string>
#include <vector>
// GLEW
#include <GL/glew.h>

// GLFW
#include <GLFW/glfw3.h>

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Shader.h"


class ShadowCubeMap
{
public:

	void ShadowConfig();

	void ShadowRender(glm::vec3 lightPos, Shader &shaderProgram);

	void ModelShadowRender(glm::vec3 lightPos, Shader &shaderProgram, int index);
	
private:

	const unsigned int SHADOW_WIDTH = 2048, SHADOW_HEIGHT = 2048;

	unsigned int depthCubeMapFBO;

	unsigned int depthCubeMap;

};