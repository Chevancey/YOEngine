#include "DirLight.h"
#include <glm/gtx/string_cast.hpp>

DirLight::DirLight( bool shadowsOn_, bool ifOn_, bool lampOn_, glm::vec3 position_, glm::vec3 diffuse_, glm::vec3 specular_, 
				   glm::vec3 ambient_) : shadowsOn(shadowsOn_) //, shadowsOn(shadowsOn_), position(position)
{
	//shader = new Shader("model.vs", "model.frag");
	
	//dirShader = shader;

	//lampObj = new Lamp;

	char tmpa[] = "res/models/lamp/uploads_files_2558223_Lightbulb.obj";
	lampModel = new GameObject(tmpa);

	this->ifOn = ifOn_;

	//if (shadowsOn_) 
	//{
	//	this->shadowsOn = 1.0f;
	//	shadow = new Shader("shadow.vs", "shadow.frag");
	//}
	//else 
	//{
	//	this->shadowsOn = 0.0f;
	//}

	this->lampOn = lampOn_;

	//this->shadowsOn = shadowsOn_;
	this->position = position_;
	this->diffuse = diffuse_;
	this->specular = specular_;
	this->ambient = ambient_;
}



//void DirLight::dirLight(Shader& shader_, bool shadowsOn_, bool ifOn_, bool lampOn_, glm::vec3 position_, 
//				   glm::vec3 diffuse_, glm::vec3 specular_, glm::vec3 ambient_) 
//{
//	if (ifOn)
//	{
//		glUniform3f(glGetUniformLocation(shader.Program, "dirLight.position"), position.x, position.y, position.z);
//		glUniform3f(glGetUniformLocation(shader.Program, "dirLight.ambient"), ambient.x, ambient.y, ambient.z);
//		glUniform3f(glGetUniformLocation(shader.Program, "dirLight.diffuse"), diffuse.x, diffuse.y, diffuse.z);
//		glUniform3f(glGetUniformLocation(shader.Program, "dirLight.specular"), diffuse.x, diffuse.y, diffuse.z);
//
//
//		glUniform1i(glGetUniformLocation(shader.Program, "dirLight.shadows"), 1);
//	}
//	else
//	{
//		glUniform3f(glGetUniformLocation(shader.Program, "dirLight.position"), position.x, position.y, position.z);
//		glUniform3f(glGetUniformLocation(shader.Program, "dirLight.ambient"), 0.1f, 0.1f, 0.1f);
//		glUniform3f(glGetUniformLocation(shader.Program, "dirLight.diffuse"), 0.0f, 0.0f, 0.0f);
//		glUniform3f(glGetUniformLocation(shader.Program, "dirLight.specular"), 0.0f, 0.0f, 0.0f);
//
//		glUniform1i(glGetUniformLocation(shader.Program, "dirLight.shadows"), 0);
//	}
//}

void DirLight::config() 
{
}

void DirLight::draw()
{
	if (ifOn)
	{
		glUniform3f(glGetUniformLocation((*shader).Program, "dirLight.position"), position.x, position.y, position.z);
		glUniform3f(glGetUniformLocation((*shader).Program, "dirLight.ambient"), ambient.x, ambient.y, ambient.z);
		glUniform3f(glGetUniformLocation((*shader).Program, "dirLight.diffuse"), diffuse.x, diffuse.y, diffuse.z);
		glUniform3f(glGetUniformLocation((*shader).Program, "dirLight.specular"), diffuse.x, diffuse.y, diffuse.z);
		

		glUniform1i(glGetUniformLocation((*shader).Program, "dirLight.shadows"), 1);
	}
	else
	{
		glUniform3f(glGetUniformLocation((*shader).Program, "dirLight.position"), position.x, position.y, position.z);
		glUniform3f(glGetUniformLocation((*shader).Program, "dirLight.ambient"), 0.1f, 0.1f, 0.1f);
		glUniform3f(glGetUniformLocation((*shader).Program, "dirLight.diffuse"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation((*shader).Program, "dirLight.specular"), 0.0f, 0.0f, 0.0f);

		glUniform1i(glGetUniformLocation((*shader).Program, "dirLight.shadows"), 0);
	}
}

void DirLight::lamp()
{
	if (lampOn) {
		//lampModel->renderObj(shader, 30.0f * position, glm::vec3(4.0f, 4.0f, 4.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	}
}

void DirLight::state(bool ifOn_) 
{
	this->ifOn = ifOn_;
}

//void DirLight::changePosition(glm::vec3 position_)
//{
//	this->position = position_;
//}

void DirLight::print() 
{
	//std::cout << glm::to_string(this->position) << std::endl;
	//std::cout << this->lampOn << std::endl;
}