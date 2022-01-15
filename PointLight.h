#pragma once
#include "Shader.h"
#include "Model.h"

//#include "ShadowMap.h"
//#include "ObjectCount.h"
//#include "DirLight.h"

class PointLight
{

public:
	
	PointLight(Shader &shader_, bool ifOn_ = true, bool shadowsOn_ = true, bool lampOn_ = true, glm::vec3 position_ = glm::vec3(0.0f, 1.0f, 0.0f), 
		glm::vec3 diffuse_ = glm::vec3(0.7f, 0.7f, 0.7f), glm::vec3 specular_ = glm::vec3(0.0f, 0.0f, 0.0f), 
		glm::vec3 ambient_ = glm::vec3(0.25f, 0.25f, 0.25f), GLfloat constant_ = 1.0f, GLfloat linear_ = 0.09f, GLfloat quadratic_ = 0.032f);

	void lamp();

	void state(bool ifOn_);
	void changePosition(glm::vec3 position_);
	//void print();
	void draw();
	//void config();
	
private:

	Shader shader;
	Model* lampModel;
	//Shader shader;

	bool ifOn;
	float shadowsOn;
	bool lampOn;
	glm::vec3 position;
	glm::vec3 diffuse;
	glm::vec3 specular;
	glm::vec3 ambient;

	GLfloat constant; 
	GLfloat linear; 
	GLfloat quadratic;

	//inherited
};