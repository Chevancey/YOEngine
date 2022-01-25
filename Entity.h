#pragma once
#include"Shader.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>

class Entity 
{

public:
	Entity();

	~Entity();

	void draw();

	void setPosition(glm::vec3 position_);
	void setRotation(glm::vec3 rotation_);
	void setScale(glm::vec3 scale_);

	glm::vec3 getPosition();
	glm::vec3 getRotation();
	glm::vec3 getScale();

	//std::shared_ptr<Shader> shader = std::make_shared<Shader>("model.vs", "model.frag");

protected:
	
	
	Shader* shader;

	glm::vec3 position;
	glm::vec3 rotation;
	glm::vec3 scale;

};