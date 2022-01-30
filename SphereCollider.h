#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>

/// The sphere collider is used for creating a invisible collision sphere which only contains mathematical data hence a structure.

struct SphereCollider 
{
	SphereCollider(glm::vec3 c, float r);
	SphereCollider();
	glm::vec3 center;
	float radious;
};