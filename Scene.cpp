#include "Scene.h"

SetScene::SetScene()
{
	//char tmpa[] = "res/models/original_crate/crate.obj";
	//crateModel = std::make_shared<GameObject>(tmpa);
	////crateModel = new Model(tmpa);

	//char tmpb[] = "res/models/barn/model.obj";
	//barnModel = std::make_shared<GameObject>(tmpb);
	////barnModel = new Model(tmpb);

	//char tmpc[] = "res/models/chicken/model.obj";
	//chickenModel = std::make_shared<GameObject>(tmpc);
	////chickenModel = new Model(tmpc);

	//char tmpd[] = "res/models/grass/model.obj";
	//floorModel = std::make_shared<GameObject>(tmpd);
	////floorModel = new Model(tmpd);

	//char tmpe[] = "res/models/fence/model.obj";
	//fenceModel = std::make_shared<GameObject>(tmpe);

	//_____________________________________________________________

	char tmpa[] = "res/models/original_crate/crate.obj";
	crateModel = std::make_shared<GameObject>(tmpa);
	//crateModel = new Model(tmpa);

	char tmpb[] = "res/models/barn/model.obj";
	barnModel = std::make_shared<GameObject>(tmpb);
	//barnModel = new Model(tmpb);

	char tmpc[] = "res/models/chicken/model.obj";
	chickenModel = std::make_shared<GameObject>(tmpc);
	//chickenModel = new Model(tmpc);

	char tmpd[] = "res/models/landscape/model.obj";
	floorModel = std::make_shared<GameObject>(tmpd);
	//floorModel = new GameObject(tmpd);

	char tmpe[] = "res/models/fence/model.obj";
	fenceModel = std::make_shared<GameObject>(tmpe);
	//fenceModel = new Model(tmpe);

	char paintingpath[] = "res/models/painting/model.obj";
	paintingModel = std::make_shared<GameObject>(paintingpath);	

	char citypath[] = "res/models/city/model.obj";
	cityModel = std::make_shared<GameObject>(citypath);

	char grasspath[] = "res/models/grass/model.obj";
	grassModel = std::make_shared<GameObject>(grasspath);

	char clockpath[] = "res/models/clock_tower/model.obj";
	clockModel = std::make_shared<GameObject>(clockpath);



	char carPath[] = "res/models/car/model.obj";
	carModel = std::make_shared<GameObject>(carPath);
	carModel2 = std::make_shared<GameObject>(carPath);

	char tmpf[] = "res/models/street/model.obj";
	streetModel = std::make_shared<GameObject>(tmpf);

	char streetlightpath [] = "res/models/streetlight/model.obj";
	streetlightModel = std::make_shared<GameObject>(streetlightpath);

}

SetScene::~SetScene() {}


void SetScene::DisplayScene(Shader &shaderProgram, int sceneID)
{
	shaderProgram.Use();

	if (sceneID == 1) {
		carModel->draw(shaderProgram);
		carModel2->draw(shaderProgram);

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
		chickenModel->setPosition(glm::vec3(5.0f, -0.08f, 7.0f));
		chickenModel->setScale(glm::vec3(0.01f, 0.01f, 0.01f));

		// Mount the back of the frame just outside the barn's rear wall (z = 9.4226).
		paintingModel->setPosition(glm::vec3(17.0f, 1.0f, 9.4226f));
		paintingModel->setScale(glm::vec3(1.0f, 1.0f, 1.0f));
		paintingModel->setRotation(glm::vec3(0.0f, -1.57079632679f, 0.0f));
		paintingModel->draw(shaderProgram);

		floorModel->draw(shaderProgram);
		floorModel->setPosition(glm::vec3(0.0f, 0.0f, 20.0f));
		floorModel->setScale(glm::vec3(250.0f, 250.0f, 250.0f));
		floorModel->setRotation(glm::vec3(0.0f, 0.0f, 0.0f));


		for (int i = -4; i < 7; i++)
		{
			streetModel->draw(shaderProgram);
			streetModel->setPosition(glm::vec3(38.50f * i, -0.2f, 25.0f));
			streetModel->setScale(glm::vec3(20.0f, 20.0f, 20.0f));

		}

		for(int i = -4; i < 7; i++) 
		{
			streetlightModel->draw(shaderProgram);
			streetlightModel->setPosition(glm::vec3(38.50f * i, -0.2f, 37.0f));
			streetlightModel->setScale(glm::vec3(2.0f, 2.0f, 2.0f));
		}
	}

	if (sceneID == 2) 
	{
		cityModel->setPosition(glm::vec3(0.0f, -10.0f, 0.0f));
		cityModel->setScale(glm::vec3(5.0f, 5.0f, 5.0f));
		cityModel->draw(shaderProgram);

		// First chicken stands on the central street, whose surface is at y = -9.
		chickenModel->setPosition(glm::vec3(0.0f, -9.0f, 0.0f));
		chickenModel->setScale(glm::vec3(0.01f, 0.01f, 0.01f));
		chickenModel->setRotation(glm::vec3(0.0f, 0.0f, 0.0f));
		chickenModel->draw(shaderProgram);


		// The generated chimney cap is at y = -10 + 5 * 25 * 0.927 = 105.875.
		chickenModel->setPosition(glm::vec3(10.5f, 105.875f, -35.0f));
		chickenModel->setScale(glm::vec3(0.01f, 0.01f, 0.01f));
		chickenModel->setRotation(glm::vec3(0.0f, 0.0f, 0.0f));
		chickenModel->draw(shaderProgram);
	}


	if (sceneID == 3)
	{
		grassModel->draw(shaderProgram);
		grassModel->setPosition(glm::vec3(0.0f, 0.0f, 0.0f));
		grassModel->setScale(glm::vec3(5.0f, 5.0f, 5.0f));

		clockModel->draw(shaderProgram);
		clockModel->setPosition(glm::vec3(0.0f, -4.0f, 0.0f));
		clockModel->setScale(glm::vec3(5.0f, 5.0f, 5.0f));

		chickenModel->draw(shaderProgram);
	}


	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

//void SetScene::renderObj(Shader& shaderProgram, Model& model, glm::vec3 pos, glm::vec3 scale, glm::vec3 angles)
//{
//	glm::mat4 obj(1);
//	obj = glm::translate(obj, pos);
//	obj = glm::rotate(obj, angles.x, glm::vec3(1.0, 0.0, 0.0));
//	obj = glm::rotate(obj, angles.y, glm::vec3(0.0, 1.0, 0.0));
//	obj = glm::rotate(obj, angles.z, glm::vec3(0.0, 0.0, 1.0));
//	obj = glm::scale(obj, scale);
//
//	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.Program, "model"), 1, GL_FALSE, glm::value_ptr(obj));
//	model.Draw(shaderProgram);
//}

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