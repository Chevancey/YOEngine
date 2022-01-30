#pragma once

#include <memory>

#include "GameObject.h"
//#include "DirLight.h"
//#include "PointLight.h"
#include "Shader.h"
#include "Camera.h"
//#include "SpotLight.h"

class SetScene
{
public:
	SetScene();
	~SetScene();
	//void LoadScene();
	//void SetMatrices(Shader &shader, Camera &camera);
	void DisplayScene(Shader &shader, int sceneID);
	//void DisplayScene(Shader &shader, SceneID);

	void renderObj(Shader& shaderProgram, Model& model, glm::vec3 pos, glm::vec3 scale, glm::vec3 angles);

	//Game Objects
	std::shared_ptr<GameObject> crateModel;
	std::shared_ptr<GameObject> barnModel;
	std::shared_ptr<GameObject> chickenModel;
	std::shared_ptr<GameObject> floorModel;
	std::shared_ptr<GameObject> fenceModel;
	std::shared_ptr<GameObject> carModel;
	std::shared_ptr<GameObject> carModel2;
	
	//static Models
	std::shared_ptr<GameObject> streetModel;
	std::shared_ptr<GameObject> streetlightModel;

	//Static lighting
	//SpotLight* streetlightLight;


private:
	int street;
};