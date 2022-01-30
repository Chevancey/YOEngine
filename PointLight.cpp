#include "PointLight.h"

//extern Shader shader;

PointLight::PointLight(bool shadowsOn_, bool ifOn_, glm::vec3 position_, float scale_,
	glm::vec3 diffuse_, glm::vec3 specular_, glm::vec3 ambient_, GLfloat constant_, GLfloat linear_, GLfloat quadratic_)
{
	//shader = new Shader("model.vs", "model.frag");
	//objCount = new ObjectCount;
	char tmpa[] = "res/models/lamp/uploads_files_2558223_Lightbulb.obj";
	lampModel = new GameObject(tmpa);

	shader = new Shader("model.vs", "model.frag");

	index = getPointCount() - 1;

	this->ifOn = ifOn_;

	this->position = position_;
	this->diffuse = diffuse_;
	this->specular = specular_;
	this->ambient = ambient_;

	this->scale = scale_;

	this->constant = constant_;
	this->linear = linear_;
	this->quadratic = quadratic_;

	if (shadowsOn_)
	{
		this->shadowsOn = 1;

		glGenFramebuffers(1, &depthMapFBO);
		//create depth textures
		glGenTextures(1, &depthMap);
		//specify that this is not a texture 2d but a cubemap
		glBindTexture(GL_TEXTURE_CUBE_MAP, depthMap);
		// 6 faces of the texture cube
		for (unsigned int i = 0; i < 6; ++i) {
			glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
		}
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		// for each dimensions S, T and R this time we clamp to edge not border
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

		//attach depth texture as FBO's depth buffer
		glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
		glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, depthMap, 0);
		glDrawBuffer(GL_NONE);
		glReadBuffer(GL_NONE);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}
	else
	{
		this->shadowsOn = 0;
	}
}

PointLight::~PointLight()
{
	//delete shader;
	//delete lampModel;
}

void PointLight::print()
{
	//std::cout << index << std::endl;
	std::cout << getPointCount() << std::endl;
}

void PointLight::draw()
{
	if (ifOn)
	{
		//std::cout<< index <<std::endl;

		shader->setInt("numberOfPointLights", getPointCount());

		shader->setVec3("pointLights[" + std::to_string(index) + "].position", position.x, position.y, position.z);
		shader->setVec3("pointLights[" + std::to_string(index) + "].ambient", ambient.x, ambient.y, ambient.z);
		shader->setVec3("pointLights[" + std::to_string(index) + "].diffuse", diffuse.x, diffuse.y, diffuse.z);
		shader->setVec3("pointLights[" + std::to_string(index) + "].specular", specular.x, specular.y, specular.z);

		shader->setFloat("pointLights[" + std::to_string(index) + "].constant", constant);
		shader->setFloat("pointLights[" + std::to_string(index) + "].linear", linear);
		shader->setFloat("pointLights[" + std::to_string(index) + "].quadratic", quadratic);

		shader->setFloat("pointLights[" + std::to_string(index) + "].scale", scale);

		shader->setInt("pointLights[" + std::to_string(index) + "].shadows", shadowsOn);
	}
	else
	{

		shader->setInt("numberOfPointLights", getPointCount());

		shader->setVec3("pointLights[" + std::to_string(index) + "].position", position.x, position.y, position.z);
		shader->setVec3("pointLights[" + std::to_string(index) + "].ambient", 0.0f, 0.0f, 0.0f);
		shader->setVec3("pointLights[" + std::to_string(index) + "].diffuse", 0.0f, 0.0f, 0.0f);
		shader->setVec3("pointLights[" + std::to_string(index) + "].specular", 0.0f, 0.0f, 0.0f);

		shader->setFloat("pointLights[" + std::to_string(index) + "].constant", 1.0f);
		shader->setFloat("pointLights[" + std::to_string(index) + "].linear", 0.09f);
		shader->setFloat("pointLights[" + std::to_string(index) + "].quadratic", 0.032f);

		shader->setFloat("pointLights[" + std::to_string(index) + "].scale", scale);

		shader->setInt("pointLights[" + std::to_string(index) + "].shadows", 0);

	}
}

void PointLight::ShadowRender(glm::vec3 lightPos, Shader& shaderProgram)
{
	// here is where we calculate the shadow transforms with perspectieve

	float near_plane = 1.0f;
	float far_plane = 100.0f;
	glm::mat4 shadowProj = glm::perspective(glm::radians(90.0f), (float)SHADOW_WIDTH / (float)SHADOW_HEIGHT, near_plane, far_plane);

	std::vector<glm::mat4> shadowTransforms;
	shadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(1.0, 0.0, 0.0), glm::vec3(0.0, -1.0, 0.0)));
	shadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(-1.0, 0.0, 0.0), glm::vec3(0.0, -1.0, 0.0)));
	shadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(0.0, 1.0, 0.0), glm::vec3(0.0, 0.0, 1.0)));
	shadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(0.0, -1.0, 0.0), glm::vec3(0.0, 0.0, -1.0)));
	shadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(0.0, 0.0, 1.0), glm::vec3(0.0, -1.0, 0.0)));
	shadowTransforms.push_back(shadowProj * glm::lookAt(lightPos, lightPos + glm::vec3(0.0, 0.0, -1.0), glm::vec3(0.0, -1.0, 0.0)));

	//set the view port to the shodow texel size
	glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
	glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
	glClear(GL_DEPTH_BUFFER_BIT);

	shaderProgram.Use();
	//input each shadow matrices to the shadowCube shader individually according to the vector specified above
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.Program, "shadowMatrices[0]"), 1, GL_FALSE, glm::value_ptr(shadowTransforms[0]));
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.Program, "shadowMatrices[1]"), 1, GL_FALSE, glm::value_ptr(shadowTransforms[1]));
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.Program, "shadowMatrices[2]"), 1, GL_FALSE, glm::value_ptr(shadowTransforms[2]));
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.Program, "shadowMatrices[3]"), 1, GL_FALSE, glm::value_ptr(shadowTransforms[3]));
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.Program, "shadowMatrices[4]"), 1, GL_FALSE, glm::value_ptr(shadowTransforms[4]));
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.Program, "shadowMatrices[5]"), 1, GL_FALSE, glm::value_ptr(shadowTransforms[5]));

	// far plane and light position is sent to the shadowCube shader
	shaderProgram.setFloat("far_plane", far_plane);
	shaderProgram.setVec3("lightPos", lightPos);
}

void PointLight::ModelShadowRender(glm::vec3 lightPos, Shader& shaderProgram, int index)
{
	shaderProgram.Use();
	// this time the far plane and light position is sent to the Model shader
	float far_plane = 100.0f;
	shaderProgram.setFloat("far_plane", far_plane);
	shaderProgram.setVec3("lightPos", lightPos);
	// and we set the texture to the 3 position after the specular, diffuse and shadow 2d samplers
	glUniform1i(glGetUniformLocation(shaderProgram.Program, "shadowCubeMap"), (3 + index));
	glActiveTexture(GL_TEXTURE0 + (3 + index));
	glBindTexture(GL_TEXTURE_CUBE_MAP, depthMap);
}

void PointLight::lamp() 
{

	lampModel->draw(*shader);
	lampModel->setPosition(position - glm::vec3(0.0f, 0.5f, 0.0f));
	lampModel->setScale(glm::vec3(3.0f, 3.0f, 3.0f));
}

void PointLight::setScale(float scale_)
{
	this->scale = scale_;
}