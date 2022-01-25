#pragma once
#include <iostream>
class SpotLightCount
{

	static int countSpot;

public:

	void static showCount();
	virtual int getSpotCount();

protected:
	SpotLightCount();

};
