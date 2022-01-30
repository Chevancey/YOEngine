#pragma once
#include"PointLight.h"
#include"SpotLightCount.h"

/// This the class for spotlights. It is similar in behavior to pointlights however doesnt contain information for shadows. It also would not be good to enherit from point lights as in needs its own counted instances.
/// There are also limitations to too many childrens in terms of performance.

class SpotLight : public DirLight, public SpotLightCount
{
public:
	SpotLight(glm::vec3 position_ = glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3 direction_ = glm::vec3(0.0f, -1.0f, 0.0f), float scale_ = 1.0f,
		glm::vec3 diffuse_ = glm::vec3(1.0f, 1.0f, 1.0f), glm::vec3 specular_ = glm::vec3(1.0f,1.0f,1.0f), glm::vec3 ambient_ = glm::vec3(0.0f,0.0f,0.0f),
		GLfloat constant_ = 1.0f, GLfloat linear_ = 0.09f, GLfloat quadratic_ = 0.032f, GLfloat cutOff_ = glm::cos(glm::radians(12.5f)), GLfloat outerCutOff_ = glm::cos(glm::radians(15.0f)));

	~SpotLight();

	void lamp();

	void setDirection(glm::vec3 direction_);

	void draw();

	void print();

private:

	int index;

	float scale;

	GLfloat constant;
	GLfloat linear;
	GLfloat quadratic;
	GLfloat cutOff;
	GLfloat outerCutOff;

	glm::vec3 direction;
};