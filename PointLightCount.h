#pragma once
#include <iostream>

/// Simple object counter for point lights.

class PointLightCount
{

	static int countPoint;

public:

	void static showCount();
	int getPointCount();

protected:
	PointLightCount();

};