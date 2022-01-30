#pragma once
#include <iostream>

///This is the object counter for spot lights and similar to point lights. They are different classes as they need to be preserved to one object child only, otherwise there would be to manny counted objects.
class SpotLightCount
{

	static int countSpot;

public:

	void static showCount();
	virtual int getSpotCount();

protected:
	SpotLightCount();

};
