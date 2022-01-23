#include "DirLight.h"
#include <glm/gtx/string_cast.hpp>

DirLight::DirLight(bool shadowsOn_, bool ifOn_, glm::vec3 position_, glm::vec3 diffuse_, glm::vec3 specular_, 
				   glm::vec3 ambient_) : shadowsOn(shadowsOn_)
{

	char tmpa[] = "res/models/lamp/uploads_files_2558223_Lightbulb.obj";
	lampModel = new GameObject(tmpa);


	shader = new Shader("model.vs", "model.frag");

	this->ifOn = ifOn_;

	this->position = position_;
	this->diffuse = diffuse_;
	this->specular = specular_;
	this->ambient = ambient_;

	if (shadowsOn_) 
	{
		this->shadowsOn = 1;
		//shadow = new Shader("shadow.vs", "shadow.frag");

		glGenFramebuffers(1, &depthMapFBO);
		//create depth textures
		glGenTextures(1, &depthMap);
		glBindTexture(GL_TEXTURE_2D, depthMap);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
		//clamp to border so the textures do not repeat
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
		float borderColor[] = { 1.0, 1.0, 1.0, 1.0 };
		glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

		//attach depthMap texture to depthMapFBO
		glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0);
		glDrawBuffer(GL_NONE);
		glReadBuffer(GL_NONE);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}
	else 
	{
		this->shadowsOn = 0;
	}

}

DirLight::~DirLight() 
{
	delete lampModel;
	//delete shadow;
}

glm::mat4 DirLight::LightMatSetup(glm::vec3 lightPos)
{
	//calc the lightspace matrix (with orthographic projection)
	float near_plane = 1.0f, far_plane = 450.0f;  //450.0f;
	glm::mat4 lightProjection = glm::ortho(-30.0f, 30.0f, -30.0f, 30.0f, near_plane, far_plane);
	glm::vec3 shadowMapPosition = lightPos * 30.0f;
	glm::mat4 lightView = glm::lookAt(shadowMapPosition, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	//glm::lookAt()
	return lightProjection * lightView;
}

void DirLight::ShadowRender(glm::vec3 lightPos, Shader& shadow)
{
	lightSpaceMatrix = LightMatSetup(position);

	shadow.Use();
	// send the light space matrix to the shadow shader
	glUniformMatrix4fv(glGetUniformLocation(shadow.Program, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(lightSpaceMatrix));
	// set the view port to shadoew texel size
	glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
	//bind frame buffer
	glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
	glClear(GL_DEPTH_BUFFER_BIT);
	//scene.DisplayScene(*shadow);
}

void DirLight::ModelShadowRender(glm::vec3 lightPos, Shader& shaderProgram)
{

	lightSpaceMatrix = LightMatSetup(position);

	shaderProgram.Use();
	//set light space matrix in the model shader program
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.Program, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(lightSpaceMatrix));

	// set the gl int of depth buffer to 2nd texture
	glUniform1i(glGetUniformLocation(shaderProgram.Program, "shadowMap"), 2);
	//call texture postion 2 (after diffuse and specular)
	glActiveTexture(GL_TEXTURE0 + 2);
	glBindTexture(GL_TEXTURE_2D, depthMap);
}

void DirLight::draw()
{
	if (ifOn)
	{
		shader->setVec3("dirLight.position", position.x, position.y, position.z);
		shader->setVec3("dirLight.ambient", ambient.x, ambient.y, ambient.z);
		shader->setVec3("dirLight.diffuse", diffuse.x, diffuse.y, diffuse.z);
		shader->setVec3("dirLight.specular", specular.x, specular.y, specular.z);
		
		shader->setInt("dirLight.shadows", shadowsOn);
	}
	else
	{
		shader->setVec3("dirLight.position", position.x, position.y, position.z);
		shader->setVec3("dirLight.ambient", 0.1f, 0.1f, 0.1f);
		shader->setVec3("dirLight.diffuse", 0.0f, 0.0f, 0.0f);
		shader->setVec3("dirLight.specular", 0.0f, 0.0f, 0.0f);

		shader->setInt("dirLight.shadows", 0);
	}
}

void DirLight::lamp()
{
	lampShader = new Shader("model.vs", "lamp.frag");
	lampModel->draw(*lampShader);
	lampModel->setPosition(position * 30.0f);
	lampModel->setScale(glm::vec3(3.0f, 3.0f, 3.0f));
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

//Shader* DirLight::shadowShader()
//{
//	return shadow;
//}