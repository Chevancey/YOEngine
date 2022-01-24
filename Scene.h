#pragma once

#include <memory>

#include "GameObject.h"
//#include "DirLight.h"
//#include "PointLight.h"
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

	void SetMatrices(Shader& ShaderProgram, Camera& camera, glm::mat4 projection);

	std::shared_ptr<GameObject> crateModel;
	std::shared_ptr<GameObject> barnModel;
	std::shared_ptr<GameObject> chickenModel;
	std::shared_ptr<GameObject> floorModel;
	std::shared_ptr<GameObject> fenceModel;

	std::shared_ptr<Model> streetModel;

	std::shared_ptr<GameObject> carModel;
	std::shared_ptr<GameObject> carModel2;
	
	//GameObject *carModel;
	//GameObject *carModel2;

	//std::shared_ptr<Model> carModel;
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
	//GameObject* floorModel;
	//Model* fenceModel;
	//Model* treeModel;


};