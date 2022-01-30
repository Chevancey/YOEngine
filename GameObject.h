#pragma once
#include "Entity.h"
#include "Model.h"

///Game object class takes the models which renders the object through the main shader (model.vs, & mondel.frag). 
///However, it also inherits from entity giving it coordinates of position, rotation, and scale.

class GameObject : public Entity
{
public:
	GameObject(GLchar* path_);
	~GameObject();
	void draw(Shader &shaderProgram);
private:
	Model* model;
};
