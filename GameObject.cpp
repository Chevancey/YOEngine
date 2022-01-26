#include "GameObject.h"

extern Shader shader;

GameObject::GameObject(GLchar *path_) {
	//char path[] = {path_};
	model = new Model(path_);

	//shader = new Shader("model.vs", "model.frag");
	//shadow = new Shader("shadow.vs", "shadow.frag");
	//shadowCube = new Shader("shadowCube.vs", "shadowCube.frag", "shadowCube.geom");

	this->rotation = glm::vec3(0.0, 0.0, 0.0);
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

void GameObject::drawDifShader(Shader& shaderProgram)
{
	//shaderProgram.Use();
	glm::mat4 obj(1);
	obj = glm::translate(obj, position);
	obj = glm::rotate(obj, rotation.x, glm::vec3(1.0, 0.0, 0.0));
	obj = glm::rotate(obj, rotation.y, glm::vec3(0.0, 1.0, 0.0));
	obj = glm::rotate(obj, rotation.z, glm::vec3(0.0, 0.0, 1.0));
	obj = glm::scale(obj, scale);

	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.Program, "model"), 1, GL_FALSE, glm::value_ptr(obj));
	(*model).Draw(shaderProgram);

}