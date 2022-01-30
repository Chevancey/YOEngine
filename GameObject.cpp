#include "GameObject.h"

extern Shader shader;

GameObject::GameObject(GLchar *path_) {
	model = new Model(path_);
	this->rotation = glm::vec3(0.0, 0.0, 0.0);
}

GameObject::~GameObject()
{
	delete model;
}

void GameObject::draw(Shader& shaderProgram)
{
	glm::mat4 obj(1);
	obj = glm::translate(obj, position);
	obj = glm::rotate(obj, rotation.x, glm::vec3(1.0, 0.0, 0.0));
	obj = glm::rotate(obj, rotation.y, glm::vec3(0.0, 1.0, 0.0));
	obj = glm::rotate(obj, rotation.z, glm::vec3(0.0, 0.0, 1.0));
	obj = glm::scale(obj, scale);

	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.Program, "model"), 1, GL_FALSE, glm::value_ptr(obj));
	(*model).Draw(shaderProgram);

}
