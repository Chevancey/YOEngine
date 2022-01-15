#include "PointLight.h"


PointLight::PointLight(Shader& shader_, bool shadowsOn_, bool ifOn_, bool lampOn_, glm::vec3 position_,
	glm::vec3 diffuse_, glm::vec3 specular_, glm::vec3 ambient_, GLfloat constant_, GLfloat linear_, GLfloat quadratic_) : shader(shader_)
{
	shader = shader_;

	char tmpa[] = "res/models/lamp/uploads_files_2558223_Lightbulb.obj";
	lampModel = new Model(tmpa);

	this->ifOn = ifOn_;

	if (shadowsOn_)
	{
		this->shadowsOn = 1.0f;
	}
	else
	{
		this->shadowsOn = 0.0f;
	}

	this->lampOn = lampOn_;

	this->position = position_;
	this->diffuse = diffuse_;
	this->specular = specular_;
	this->ambient = ambient_;

	this->constant = constant_;
	this->linear = linear_;
	this->quadratic = quadratic_;
}


void PointLight::draw()
{
	if (ifOn)
	{
		glUniform3f(glGetUniformLocation(shader.Program, "pointLights[0].position"), position.x, position.y, position.z);
		glUniform3f(glGetUniformLocation(shader.Program, "pointLights[0].ambient"), ambient.x, ambient.y, ambient.z);
		glUniform3f(glGetUniformLocation(shader.Program, "pointLights[0].diffuse"), diffuse.x, diffuse.y, diffuse.z);
		glUniform3f(glGetUniformLocation(shader.Program, "pointLights[0].specular"), diffuse.x, diffuse.y, diffuse.z);

		glUniform1f(glGetUniformLocation(shader.Program, "pointLights[0].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(shader.Program, "pointLights[0].linear"), 0.09f);
		glUniform1f(glGetUniformLocation(shader.Program, "pointLights[0].quadratic"), 0.032f);

		glUniform1i(glGetUniformLocation(shader.Program, "pointLights[0].shadows"), 1);
	}
	else
	{
		glUniform3f(glGetUniformLocation(shader.Program, "pointLights[0].position"), position.x, position.y, position.z);
		glUniform3f(glGetUniformLocation(shader.Program, "pointLights[0].ambient"), 0.1f, 0.1f, 0.1f);
		glUniform3f(glGetUniformLocation(shader.Program, "pointLights[0].diffuse"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(shader.Program, "pointLights[0].specular"), 0.0f, 0.0f, 0.0f);

		glUniform1f(glGetUniformLocation(shader.Program, "pointLights[0].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(shader.Program, "pointLights[0].linear"), 0.09f);
		glUniform1f(glGetUniformLocation(shader.Program, "pointLights[0].quadratic"), 0.032f);

		glUniform1i(glGetUniformLocation(shader.Program, "pointLights[0].shadows"), 0);
	}
}

void PointLight::lamp() {
	if (lampOn) {
		//lampModel->renderObj(shader, position, glm::vec3(4.0f, 4.0f, 4.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	}
}

void PointLight::state(bool ifOn_)
{
	this->ifOn = ifOn_;
}

void PointLight::changePosition(glm::vec3 position_)
{
	this->position = position_;
}