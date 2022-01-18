#include "ObjectCount.h"

int ObjectCount::count = 0;

void ObjectCount::showCount() {
	std::cout << count << std::endl;
}

int ObjectCount::getCount() {
	return count;
}

ObjectCount::ObjectCount() {
	count++;
}
