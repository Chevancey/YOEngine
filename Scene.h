#pragma once

#include <memory>

#include "GameObject.h"
#include "Shader.h"
#include "Camera.h"

class SetScene
{
public:
	SetScene();
	~SetScene();
	//void LoadScene();
	//void SetMatrices(Shader &shader, Camera &camera);
	void DisplayScene(Shader &shader);

	void renderObj(Shader& shaderProgram, Model& model, glm::vec3 pos, glm::vec3 scale, glm::vec3 angles);

	std::shared_ptr<Model> crateModel;
	std::shared_ptr<Model> barnModel;
	std::shared_ptr<Model> chickenModel;
	std::shared_ptr<Model> floorModel;
	std::shared_ptr<Model> fenceModel;
private:

	//std::shared_ptr<Model> model;
	//std::shared_ptr<Model> crateModel;
	//std::shared_ptr<GameObject> model;

	//std::shared_ptr<GameObject> crateModel;
	//std::shared_ptr<GameObject> barnModel;
	//std::shared_ptr<GameObject> chickenModel;
	//std::shared_ptr<GameObject> floorModel;
	//std::shared_ptr<GameObject> fenceModel;



	//Model* crateModel;
	//Model* barnModel;
	//Model* chickenModel;
	//Model* floorModel;
	//Model* fenceModel;
	//Model* treeModel;


};