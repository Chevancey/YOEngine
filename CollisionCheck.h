#pragma once
#include<math.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>
#include "SphereCollider.h"

class ColliderCheck 
{
public:
	static ColliderCheck* get();
	bool SphereToSphere(const SphereCollider* sphereOne, const SphereCollider* sphereTwo);
	bool PointToSphere(const glm::vec3& point, const SphereCollider& sphere);
private:
	ColliderCheck();
};