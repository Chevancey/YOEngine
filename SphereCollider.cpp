#include "SphereCollider.h"

SphereCollider::SphereCollider(glm::vec3 c, float r) : center(c), radious(r) {}

SphereCollider::SphereCollider()
{
	center = glm::vec3(0);
	radious = 1.0f;
}