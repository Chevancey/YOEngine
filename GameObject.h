#pragma once
#include "Entity.h"
#include "Model.h"

class GameObject : public Entity
{
public:
	GameObject(GLchar* path_);
	void draw(Shader &shaderProgram);
	void drawDifShader(Shader& shaderProgram);
private:
	Model* model;
};