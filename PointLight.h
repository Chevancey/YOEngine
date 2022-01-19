#pragma once
#include "Shader.h"
#include "Model.h"

//#include "ShadowMap.h"
#include "ObjectCount.h"
#include "DirLight.h"

//#include <iostream>
#include<string>


class PointLight : public DirLight, public ObjectCount  // this is just to count the total amout of point lights so it can be passed on to the shader.
{

public:
	
	PointLight(bool ifOn_ = true, bool shadowsOn_ = true, glm::vec3 position_ = glm::vec3(0.0f, 1.0f, 0.0f), float scale_ = 1.0f,
		glm::vec3 diffuse_ = glm::vec3(0.7f, 0.7f, 0.7f), glm::vec3 specular_ = glm::vec3(0.7f, 0.7f, 0.7f), glm::vec3 ambient_ = glm::vec3(0.0f, 0.0f, 0.0f), 
		GLfloat constant_ = 1.0f, GLfloat linear_ = 0.09f, GLfloat quadratic_ = 0.032f);

	void lamp();

	//void state(bool ifOn_);
	//void changePosition(glm::vec3 position_);
	void setScale(float scale_);
	//void print();
	void draw();

	void ShadowRender(glm::vec3 lightPos, Shader& shaderProgram);

	void ModelShadowRender(glm::vec3 lightPos, Shader& shaderProgram, int index);
	//void config();

	//void ShadowConfig();

	//void ShadowRender(glm::vec3 lightPos, Shader& shaderProgram);

	//void ModelShadowRender(glm::vec3 lightPos, Shader& shaderProgram, int index);

	void count();
	//ObjectCount* objCount;
private:

	//Shader shader;
	//Model* lampModel;
	//Shader shader;

	//bool ifOn;
	//float shadowsOn;
	//bool lampOn;
	//glm::vec3 position;
	//glm::vec3 diffuse;
	//glm::vec3 specular;
	//glm::vec3 ambient;

	float scale;
	int index;
	GLfloat constant; 
	GLfloat linear; 
	GLfloat quadratic;

private:
	const unsigned int SHADOW_WIDTH = 2048, SHADOW_HEIGHT = 2048;

	//inherited
};