#include "Entity.h"



Entity::Entity() 
{
	position = glm::vec3(0.0, 0.0, 0.0);
	rotation = glm::vec3(1.0, 1.0, 1.0);
	scale = glm::vec3(1.0, 1.0, 1.0);
}

Entity::~Entity()
{

}

void Entity::draw() {
	
}

void Entity::setPosition(glm::vec3 position_)
{
	this->position = position_;
}

void Entity::setRotation(glm::vec3 rotation_)
{
	this->rotation = rotation_;
}

void Entity::setScale(glm::vec3 scale_)
{
	this->scale = scale_;
}

glm::vec3 Entity::getPosition()
{
	return position;
}

glm::vec3 Entity::getRotation()
{
	return rotation;
}

glm::vec3 Entity::getScale()
{
	return scale;
}