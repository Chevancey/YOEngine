#pragma once

#include "Entity.h"
#include "GameObject.h"
#include "Scene.h"


/// This class is responsible for the creation of directional light. Values specified are sent to shader and received to adjust to appropriate lighting. Shadows are optional and specified in constructor.


class DirLight : public Entity
{
public:
	DirLight(bool shadowsOn_ = true, bool ifOn_ = true, glm::vec3 position_ = glm::vec3(0.0f, 1.0f, 0.0f),
			 glm::vec3 diffuse_ = glm::vec3(0.7f, 0.7f, 0.7f), glm::vec3 specular_ = glm::vec3(0.0f, 0.0f, 0.0f), 
			 glm::vec3 ambient_ = glm::vec3(0.15f, 0.15f, 0.15f));
	
	~DirLight();

	void lamp();
	
	void state(bool ifOn_);

	void draw();

	void ShadowRender(glm::vec3 lightPos, Shader& shadow);
	void ModelShadowRender(glm::vec3 lightPos, Shader& shader);

protected:
	//Shader* shadow;
	GameObject* lampModel;

	bool ifOn;
	int shadowsOn;

	glm::vec3 diffuse;
	glm::vec3 specular;
	glm::vec3 ambient;

	//shadow stuff herre:
	unsigned int depthMapFBO;
	unsigned int depthMap;

	glm::mat4 lightProjection, lightView;
	glm::mat4 lightSpaceMatrix;


private:
	const unsigned int SHADOW_WIDTH = 2048, SHADOW_HEIGHT = 2048;
	glm::mat4 LightMatSetup(glm::vec3 lightPos);
};