#pragma once
#include <iostream>
class ObjectCount
{

	static int count;

public:

	void static showCount();
	int getCount();

protected:
	ObjectCount();

};

//int ObjectCount::count = 0;