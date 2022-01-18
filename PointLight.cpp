#include "PointLight.h"


PointLight::PointLight(bool shadowsOn_, bool ifOn_, bool lampOn_, glm::vec3 position_, float scale_,
	glm::vec3 diffuse_, glm::vec3 specular_, glm::vec3 ambient_, GLfloat constant_, GLfloat linear_, GLfloat quadratic_)
{
	//shader = new Shader("model.vs", "model.frag");
	//objCount = new ObjectCount;
	char tmpa[] = "res/models/lamp/uploads_files_2558223_Lightbulb.obj";
	lampModel = new GameObject(tmpa);

	index = getCount() - 1;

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

	this->scale = scale_;

	this->constant = constant_;
	this->linear = linear_;
	this->quadratic = quadratic_;
}


void PointLight::draw()
{
	//for (int i = 0; 1 < getCount(); i++) 
	// {
	if (ifOn)
	{

		//std::string iString = ;
		//const char* c_str = i.c_str();
		//std::string iString = (i.c_str());
		//std::cout<< index <<std::endl;
		//int i = 1;
		glUniform1i(glGetUniformLocation((*shader).Program, "numberOfPointLights"), getCount());
		shader->setVec3("pointLights[" + std::to_string(index) + "].position", position.x, position.y, position.z);

		shader->setVec3("pointLights[" + std::to_string(index) + "].ambient", ambient.x, ambient.y, ambient.z);
		shader->setVec3("pointLights[" + std::to_string(index) + "].diffuse", diffuse.x, diffuse.y, diffuse.z);
		shader->setVec3("pointLights[" + std::to_string(index) + "].specular", specular.x, specular.y, specular.z);

		shader->setFloat("pointLights[" + std::to_string(index) + "].constant", 1.0f);
		shader->setFloat("pointLights[" + std::to_string(index) + "].linear", 0.09f);
		shader->setFloat("pointLights[" + std::to_string(index) + "].quadratic", 0.032f);

		//shader->setInt("pointLights[" + std::to_string(index) + "].scale", scale);


		//glUniform3f(glGetUniformLocation((*shader).Program, "pointLights[0].position"), position.x, position.y, position.z);

		//glUniform3f(glGetUniformLocation((*shader).Program, "pointLights[0].ambient"), ambient.x, ambient.y, ambient.z);
		//glUniform3f(glGetUniformLocation((*shader).Program, "pointLights[0].diffuse"), diffuse.x, diffuse.y, diffuse.z);
		//glUniform3f(glGetUniformLocation((*shader).Program, "pointLights[0].specular"), specular.x, specular.y, specular.z);

		glUniform1f(glGetUniformLocation((*shader).Program, "pointLights[0].scale"), scale);

		glUniform1i(glGetUniformLocation((*shader).Program, "pointLights[0].shadows"), 1);

		//==================================================================================

		glUniform1f(glGetUniformLocation((*shader).Program, "pointLights[1].scale"), scale);

		glUniform1i(glGetUniformLocation((*shader).Program, "pointLights[1].shadows"), 1);
	}
	else
	{
		glUniform3f(glGetUniformLocation((*shader).Program, "pointLights[0].position"), position.x, position.y, position.z);
		glUniform3f(glGetUniformLocation((*shader).Program, "pointLights[0].ambient"), 0.1f, 0.1f, 0.1f);
		glUniform3f(glGetUniformLocation((*shader).Program, "pointLights[0].diffuse"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation((*shader).Program, "pointLights[0].specular"), 0.0f, 0.0f, 0.0f);

		glUniform1f(glGetUniformLocation((*shader).Program, "pointLights[0].scale"), scale);

		glUniform1f(glGetUniformLocation((*shader).Program, "pointLights[0].constant"), 1.0f);
		glUniform1f(glGetUniformLocation((*shader).Program, "pointLights[0].linear"), 0.09f);
		glUniform1f(glGetUniformLocation((*shader).Program, "pointLights[0].quadratic"), 0.032f);

		glUniform1i(glGetUniformLocation((*shader).Program, "pointLights[0].shadows"), 0);

	}
	//}
}

void PointLight::lamp() {
	if (lampOn) {
		lampModel->draw();
		lampModel->setPosition(position);
		lampModel->setScale(glm::vec3(1.5f, 1.5f, 1.5f));
	}
}

//void PointLight::count() 
//{
	//showCount();
//}

//void PointLight::state(bool ifOn_)
//{
//	this->ifOn = ifOn_;
//}
//
//void PointLight::changePosition(glm::vec3 position_)
//{
//	this->position = position_;
//}

void PointLight::setScale(float scale_)
{
	this->scale = scale_;
}