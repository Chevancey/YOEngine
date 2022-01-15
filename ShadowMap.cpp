#include <iostream>

// GLEW
#include <GL/glew.h>

// GLFW
#include <GLFW/glfw3.h>

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "ShadowMap.h"


void ShadowMap::ShadowConfig() 
{
	// generate frame buffer object for depthmap
	glGenFramebuffers(1, &depthMapFBO);
	//create depth textures
	glGenTextures(1, &depthMap);
	glBindTexture(GL_TEXTURE_2D, depthMap);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
	//clamp to border so the textures do not repeat
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	float borderColor[] = { 1.0, 1.0, 1.0, 1.0 };
	glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

	//attach depthMap texture to depthMapFBO
	glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0);
	glDrawBuffer(GL_NONE);
	glReadBuffer(GL_NONE);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

glm::mat4 ShadowMap::LightMatSetup(glm::vec3 lightPos)
{
	//calc the lightspace matrix (with orthographic projection)
	float near_plane = 1.0f, far_plane = 450.0f;
	glm::mat4 lightProjection = glm::ortho(-30.0f, 30.0f, -30.0f, 30.0f, near_plane, far_plane);
	glm::mat4 lightView = glm::lookAt(30.0f*lightPos, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	return lightProjection * lightView;
}


void ShadowMap::ShadowRender(glm::vec3 lightPos, Shader &shaderProgram)
{ 
	lightSpaceMatrix = LightMatSetup(lightPos);

	shaderProgram.Use();
	// send the light space matrix to the shadow shader
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.Program, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(lightSpaceMatrix));
	// set the view port to shadoew texel size
	glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
	//bind frame buffer
	glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
	glClear(GL_DEPTH_BUFFER_BIT);
}

void ShadowMap::ModelShadowRender(glm::vec3 lightPos, Shader &shaderProgram)
{

	lightSpaceMatrix = LightMatSetup(lightPos);

	shaderProgram.Use();
	//set light space matrix in the model shader program
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.Program, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(lightSpaceMatrix));

	// set the gl int of depth buffer to 2nd texture
	glUniform1i(glGetUniformLocation(shaderProgram.Program, "shadowMap"), 2);
	//call texture postion 2 (after diffuse and specular)
	glActiveTexture(GL_TEXTURE0 + 2);
	glBindTexture(GL_TEXTURE_2D, depthMap);
}

