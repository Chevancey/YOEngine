#pragma once
#include <iostream>
class PointLightCount
{

	static int countPoint;

public:

	void static showCount();
	int getPointCount();

protected:
	PointLightCount();

};