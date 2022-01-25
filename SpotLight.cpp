#include "SpotLight.h"
#include <string>
SpotLight::SpotLight(glm::vec3 position_, glm::vec3 direction_, float scale_,
	glm::vec3 diffuse_, glm::vec3 specular_, glm::vec3 ambient_,
	GLfloat constant_, GLfloat linear_, GLfloat quadratic_, GLfloat cutOff_, GLfloat outerCutOff_) 
{
	char tmpa[] = "res/models/lamp/uploads_files_2558223_Lightbulb.obj";
	lampModel = new GameObject(tmpa);

	shader = new Shader("model.vs", "model.frag");
	lampShader = new Shader("lamp.vs", "lamp.frag");

	index = getSpotCount() - 1;

	this->position = position_;
	this->direction = direction_;

	this->diffuse = diffuse_;
	this->specular = specular_;
	this->ambient = ambient_;

	this->scale = scale_;

	this->constant = constant_;
	this->linear = linear_;
	this->quadratic = quadratic_;

	this->cutOff = cutOff_;
	this->outerCutOff = outerCutOff_;
}

SpotLight::~SpotLight() 
{
	//delete shader;
	//delete lampShader;
}

void SpotLight::print()
{
	//std::cout << index << std::endl;
	std::cout << getSpotCount() << std::endl;
}

void SpotLight::lamp() 
{
	lampModel->draw(*lampShader);
	lampModel->setPosition(position);
	lampModel->setScale(glm::vec3(3.0f, 3.0f, 3.0f));
}

void SpotLight::draw()
{
	if (ifOn)
	{

		shader->setInt("numberOfSpotLights", getSpotCount());

		shader->setVec3("spotLights[" + std::to_string(index) + "].position", position.x, position.y, position.z);
		shader->setVec3("spotLights[" + std::to_string(index) + "].direction", direction.x, direction.y, direction.z);

		shader->setVec3("spotLights[" + std::to_string(index) + "].ambient", ambient.x, ambient.y, ambient.z);
		shader->setVec3("spotLights[" + std::to_string(index) + "].diffuse", diffuse.x, diffuse.y, diffuse.z);
		shader->setVec3("spotLights[" + std::to_string(index) + "].specular", specular.x, specular.y, specular.z);

		shader->setFloat("spotLights[" + std::to_string(index) + "].constant", constant);
		shader->setFloat("spotLights[" + std::to_string(index) + "].linear", linear);
		shader->setFloat("spotLights[" + std::to_string(index) + "].quadratic", quadratic);

		shader->setFloat("spotLights[" + std::to_string(index) + "].cutOff", cutOff);
		shader->setFloat("spotLights[" + std::to_string(index) + "].outerCutOff", outerCutOff);

		//shader->setFloat("spotLights[" + std::to_string(index) + "].scale", scale);
	}
	else
	{

		shader->setInt("numberOfSpotLights", getSpotCount());

		shader->setVec3("spotLights[" + std::to_string(index) + "].position", position.x, position.y, position.z);
		shader->setVec3("spotLights[" + std::to_string(index) + "].direction", direction.x, direction.y, direction.z);

		shader->setVec3("spotLights[" + std::to_string(index) + "].ambient", 0.0f, 0.0f, 0.0f);
		shader->setVec3("spotLights[" + std::to_string(index) + "].diffuse", 0.0f, 0.0f, 0.0f);
		shader->setVec3("spotLights[" + std::to_string(index) + "].specular", 0.0f, 0.0f, 0.0f);

		shader->setFloat("spotLights[" + std::to_string(index) + "].constant", 1.0f);
		shader->setFloat("spotLights[" + std::to_string(index) + "].linear", 0.09f);
		shader->setFloat("spotLights[" + std::to_string(index) + "].quadratic", 0.032f);
		
		shader->setFloat("spotLights[" + std::to_string(index) + "].cutOff", 0.032f);
		shader->setFloat("spotLights[" + std::to_string(index) + "].outerCutOff", 0.032f);

		//shader->setFloat("spotLights[" + std::to_string(index) + "].scale", scale);

	}
}

void SpotLight::setDirection(glm::vec3 direction_) 
{
	direction = direction_;
}