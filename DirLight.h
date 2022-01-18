#pragma once
#include "Shader.h"
#include "Entity.h"
//#include "Model.h"
#include "ShadowMap.h"
#include "GameObject.h"

class DirLight : public Entity
{
public:
	DirLight(bool shadowsOn_ = true, bool ifOn_ = true, bool lampOn_ = true, glm::vec3 position_ = glm::vec3(0.0f, 1.0f, 0.0f),
			 glm::vec3 diffuse_ = glm::vec3(0.7f, 0.7f, 0.7f), glm::vec3 specular_ = glm::vec3(0.0f, 0.0f, 0.0f), 
			 glm::vec3 ambient_ = glm::vec3(0.25f, 0.25f, 0.25f));

	//void dirLight(Shader& shader_, bool shadowsOn_ = true, bool ifOn_ = true, bool lampOn_ = true, glm::vec3 position_ = glm::vec3(0.0f, 1.0f, 0.0f),
	//	glm::vec3 diffuse_ = glm::vec3(0.7f, 0.7f, 0.7f), glm::vec3 specular_ = glm::vec3(0.0f, 0.0f, 0.0f),
	//	glm::vec3 ambient_ = glm::vec3(0.25f, 0.25f, 0.25f));
	
	//~DirLight();

	void lamp();
	
	void state(bool ifOn_);
	//void changePosition(glm::vec3 position_);
	void print();
	void draw();
	void config();

protected:	
	//Shader shader;
	//ShadowMap* shadowMap;
	//Shader* shadow;
	GameObject* lampModel;
	//Shader shader;
	//std::shared_ptr<Shader> dirShader;
	bool ifOn;
	float shadowsOn;
	bool lampOn;
	//glm::vec3 position;
	glm::vec3 diffuse;
	glm::vec3 specular;
	glm::vec3 ambient;
};