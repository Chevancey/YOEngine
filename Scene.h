#pragma once

#include <memory>

#include "GameObject.h"

#include "Shader.h"
#include "Camera.h"

/// This class is responsible for instanciating any game objects. This is done is such a matter so that shadows can be displayed for these objects.
/// It does not limit the user for updating position, rotation or scale as the can be accessed through the scene its self.

class SetScene
{
public:
	SetScene();
	~SetScene();

	void DisplayScene(Shader &shader, int sceneID);

	//Game Objects
	std::shared_ptr<GameObject> crateModel;
	std::shared_ptr<GameObject> barnModel;
	std::shared_ptr<GameObject> chickenModel;
	std::shared_ptr<GameObject> floorModel;
	std::shared_ptr<GameObject> fenceModel;
	std::shared_ptr<GameObject> carModel;
	std::shared_ptr<GameObject> carModel2;
	std::shared_ptr<GameObject> paintingModel;
	std::shared_ptr<GameObject> cityModel;
	std::shared_ptr<GameObject> grassModel;
	std::shared_ptr<GameObject> clockModel;
	


private:
	//repeated Models
	std::shared_ptr<GameObject> streetModel;
	std::shared_ptr<GameObject> streetlightModel;
};