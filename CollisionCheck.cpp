#include "CollisionCheck.h"

static ColliderCheck* _instance = nullptr;

ColliderCheck* ColliderCheck::get()
{
	if (_instance == nullptr)
	{
		_instance = new ColliderCheck();
	}
	return _instance;
}

bool ColliderCheck::SphereToSphere(const SphereCollider* sphereOne, const SphereCollider* sphereTwo)
{
	if (sphereOne == nullptr || sphereTwo == nullptr) 
	{
		throw("null expception");
	}

	float distance = sqrt
	(
		(sphereOne->center.x - sphereTwo->center.x) * (sphereOne->center.x - sphereTwo->center.x) +
		(sphereOne->center.y - sphereTwo->center.y) * (sphereOne->center.y - sphereTwo->center.y) +
		(sphereOne->center.z - sphereTwo->center.z) * (sphereOne->center.z - sphereTwo->center.z)
	);
	return distance < (sphereOne->radious + sphereTwo->radious);
}

bool ColliderCheck::PointToSphere(const glm::vec3& point, const SphereCollider& sphere)
{
	float distance = sqrt
	(
		(point.x - sphere.center.x) * (point.x - sphere.center.x) +
		(point.y - sphere.center.y) * (point.y - sphere.center.y) +
		(point.z - sphere.center.z) * (point.z - sphere.center.z)
	);
	return distance < sphere.radious;
}

ColliderCheck::ColliderCheck() {}