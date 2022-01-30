#pragma once
#include "Shader.h"
#include "Model.h"

#include "DirLight.h"
#include "PointLightCount.h"

#include<string>

/// Point light inherits for directional lighting and an object counter. This is done so that the number of point lights can be sent to the shader to limit excess memory usage in shader.

class PointLight : public DirLight, private PointLightCount  // this is just to count the total amout of point lights so it can be passed on to the shader.
{

public:
	
	PointLight(bool ifOn_ = true, bool shadowsOn_ = true, glm::vec3 position_ = glm::vec3(0.0f, 1.0f, 0.0f), float scale_ = 1.0f,
		glm::vec3 diffuse_ = glm::vec3(0.7f, 0.7f, 0.7f), glm::vec3 specular_ = glm::vec3(0.7f, 0.7f, 0.7f), glm::vec3 ambient_ = glm::vec3(0.0f, 0.0f, 0.0f), 
		GLfloat constant_ = 1.0f, GLfloat linear_ = 0.09f, GLfloat quadratic_ = 0.032f);

	~PointLight();

	void lamp();

	void setScale (float scale_);

	void draw();

	void ShadowRender(glm::vec3 lightPos, Shader& shaderProgram);

	void ModelShadowRender(glm::vec3 lightPos, Shader& shaderProgram, int index);

	void print();

private:

	int index;
	float scale;

	GLfloat constant; 
	GLfloat linear; 
	GLfloat quadratic;


	const unsigned int SHADOW_WIDTH = 2048, SHADOW_HEIGHT = 2048;
};