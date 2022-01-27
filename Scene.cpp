#include "Scene.h"

SetScene::SetScene()
{
	//char tmpa[] = "res/models/crate/box 01.obj";
	//crateModel = std::make_shared<GameObject>(tmpa);
	////crateModel = new Model(tmpa);

	//char tmpb[] = "res/models/barn/Rbarn15.obj";
	//barnModel = std::make_shared<GameObject>(tmpb);
	////barnModel = new Model(tmpb);

	//char tmpc[] = "res/models/chicken/Chicky.obj";
	//chickenModel = std::make_shared<GameObject>(tmpc);
	////chickenModel = new Model(tmpc);

	//char tmpd[] = "res/models/floor/woodsurface.obj";
	//floorModel = std::make_shared<GameObject>(tmpd);
	////floorModel = new Model(tmpd);

	//char tmpe[] = "res/models/fence/gatefence.obj";
	//fenceModel = std::make_shared<GameObject>(tmpe);

	//_____________________________________________________________

	char tmpa[] = "res/models/crate/box 01.obj";
	crateModel = std::make_shared<GameObject>(tmpa);
	//crateModel = new Model(tmpa);

	char tmpb[] = "res/models/barn/Rbarn15.obj";
	barnModel = std::make_shared<GameObject>(tmpb);
	//barnModel = new Model(tmpb);

	char tmpc[] = "res/models/chicken/Chicky.obj";
	chickenModel = std::make_shared<GameObject>(tmpc);
	//chickenModel = new Model(tmpc);

	char tmpd[] = "res/models/floor/LandScape.obj";
	floorModel = std::make_shared<GameObject>(tmpd);
	//floorModel = new GameObject(tmpd);

	char tmpe[] = "res/models/fence/gatefence.obj";
	fenceModel = std::make_shared<GameObject>(tmpe);
	//fenceModel = new Model(tmpe);

	char tmpf[] = "res/models/street - Copy/street.obj";
	streetModel = std::make_shared<Model>(tmpf);
	
	
	char carPath[] = "res/models/car/free_car_001.obj";
	carModel = std::make_shared<GameObject>(carPath);
	//GameObject carModel(bruh);
	//carModel = new GameObject(bruh);

	//char bruh2[] = "res/models/car/free_car_001.obj";
	carModel2 = std::make_shared<GameObject>(carPath);

}

//SetScene::SetScene() {}

SetScene::~SetScene() 
{
	//delete crateModel;
	//delete barnModel;
	//delete chickenModel;
	//delete floorModel;
	//delete fenceModel;
	//delete treeModel;

}


void SetScene::DisplayScene(Shader &shaderProgram)
{
	shaderProgram.Use();
	// Here is where we render the objects in the scene.
	carModel->draw(shaderProgram);
	carModel2->draw(shaderProgram);

	//barnModel->draw(shaderProgram);
	//renderObj(shaderProgram, (*floorModel), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(5.0f, 5.0f, 5.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	
	//floorModel->draw();
	//floorModel->setPosition(glm::vec3(0.0f, 0.0f, 0.0f));
	//floorModel->setScale(glm::vec3(5.0f, 5.0f, 5.0f));

	barnModel->draw(shaderProgram);
	barnModel->setPosition(glm::vec3(20.0f, 0.0f, 0.0f));
	barnModel->setScale(glm::vec3(0.01f, 0.01f, 0.01f));


	fenceModel->draw(shaderProgram);
	fenceModel->setPosition(glm::vec3(25.0f, -0.1f, 4.0f));
	fenceModel->setScale(glm::vec3(0.75f, 0.75f, 0.75f));
	fenceModel->setRotation(glm::vec3(0.0f, -3.1415f, 0.0f));

	fenceModel->draw(shaderProgram);
	fenceModel->setPosition(glm::vec3(glm::vec3(0.0f, -0.1f, 19.0f)));
	fenceModel->setScale(glm::vec3(0.75f, 0.75f, 0.75f));
	fenceModel->setRotation(glm::vec3(0.0f, 0.0f, 0.0f));

	crateModel->draw(shaderProgram);
	crateModel->setPosition(glm::vec3(20.0f, 0.0f, 15.0f));
	crateModel->setScale(glm::vec3(1.0f, 1.0f, 1.0f));

	crateModel->draw(shaderProgram);
	crateModel->setPosition(glm::vec3(20.1f, 0.95f, 15.1f));
	crateModel->setScale(glm::vec3(1.0f, 1.0f, 1.0f));

	crateModel->draw(shaderProgram);
	crateModel->setPosition(glm::vec3(20.1f, 0.95f, 15.1f));
	crateModel->setScale(glm::vec3(1.0f, 1.0f, 1.0f));

	chickenModel->draw(shaderProgram);
	chickenModel->setPosition(glm::vec3(5.0f, 0.0f, 7.0f));
	chickenModel->setScale(glm::vec3(0.01f, 0.01f, 0.01f));

	//renderObj(shaderProgram, (*barnModel), glm::vec3(20.0f, 0.0f, 0.0f), glm::vec3(0.01f, 0.01f, 0.01f), glm::vec3(0.0f, 0.0f, 0.0f));

	//renderObj(shaderProgram, (*fenceModel), glm::vec3(25.0f, -0.1f, 4.0f), glm::vec3(0.75f, 0.75f, 0.75f), glm::vec3(0.0f, -3.1415f, 0.0f));

	//renderObj(shaderProgram, (*fenceModel), glm::vec3(0.0f, -0.1f, 19.0f), glm::vec3(0.75f, 0.75f, 0.75f), glm::vec3(0.0f, 0.0f, 0.0f));

	//renderObj(shaderProgram, (*crateModel), glm::vec3(20.0f, 0.0f, 15.0f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec3(0.0f, 0.0f, 0.0f));

	//renderObj(shaderProgram, (*crateModel), glm::vec3(20.1f, 0.95f, 15.1f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec3(0.0f, 0.0f, 0.0f));

	//renderObj(shaderProgram, (*chickenModel), glm::vec3(5.0f, 0.0f, 7.0f), glm::vec3(0.01f, 0.01f, 0.01f), glm::vec3(0.0f, 0.0f, 0.0f));

	renderObj(shaderProgram, (*streetModel), glm::vec3(-38.50f * 2.0f, -0.2f, 25.0f), glm::vec3(20.0f, 20.0f, 20.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	renderObj(shaderProgram, (*streetModel), glm::vec3(-38.50f, -0.2f, 25.0f), glm::vec3(20.0f, 20.0f, 20.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	renderObj(shaderProgram, (*streetModel), glm::vec3(0.0f, -0.2f, 25.0f), glm::vec3(20.0f, 20.0f, 20.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	renderObj(shaderProgram, (*streetModel), glm::vec3(38.50f, -0.2f, 25.0f), glm::vec3(20.0f, 20.0f, 20.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	renderObj(shaderProgram, (*streetModel), glm::vec3(38.50f * 2, -0.2f, 25.0f), glm::vec3(20.0f, 20.0f, 20.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	renderObj(shaderProgram, (*streetModel), glm::vec3(38.50f * 3, -0.2f, 25.0f), glm::vec3(20.0f, 20.0f, 20.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	renderObj(shaderProgram, (*streetModel), glm::vec3(38.50f * 4, -0.2f, 25.0f), glm::vec3(20.0f, 20.0f, 20.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	


	floorModel->draw(shaderProgram);
	floorModel->setPosition(glm::vec3(0.0f, 0.0f, 20.0f));
	floorModel->setScale(glm::vec3(250.0f,250.0f, 250.0f));
	floorModel->setRotation(glm::vec3(0.0f, 0.0f, 0.0f));

	//barnModel->draw();
	//barnModel->setPosition(glm::vec3(20.0f, 0.0f, 0.0f));
	//barnModel->setScale(glm::vec3(0.01f, 0.01f, 0.01f));
	//barnModel->setRotation(glm::vec3(0.0f, 0.0f, 0.0f));

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void SetScene::renderObj(Shader& shaderProgram, Model& model, glm::vec3 pos, glm::vec3 scale, glm::vec3 angles)
{
	glm::mat4 obj(1);
	obj = glm::translate(obj, pos);
	obj = glm::rotate(obj, angles.x, glm::vec3(1.0, 0.0, 0.0));
	obj = glm::rotate(obj, angles.y, glm::vec3(0.0, 1.0, 0.0));
	obj = glm::rotate(obj, angles.z, glm::vec3(0.0, 0.0, 1.0));
	obj = glm::scale(obj, scale);

	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.Program, "model"), 1, GL_FALSE, glm::value_ptr(obj));
	model.Draw(shaderProgram);
}

//void SetScene::SetMatrices(Shader& ShaderProgram, Camera& camera, glm::mat4 projection) 
//{
//	ShaderProgram.Use();
//	glm::mat4 view(1);
//	view = camera.GetViewMatrix();
//
//	GLint viewPosLoc = glGetUniformLocation(ShaderProgram.Program, "viewPos");
//	glUniform3f(viewPosLoc, camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
//
//	glUniformMatrix4fv(glGetUniformLocation(ShaderProgram.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
//	glUniformMatrix4fv(glGetUniformLocation(ShaderProgram.Program, "view"), 1, GL_FALSE, glm::value_ptr(view));
//
//	glUniform1f(glGetUniformLocation(ShaderProgram.Program, "material.shininess"), 32.0f);
//}