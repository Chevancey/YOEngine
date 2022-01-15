#include "ObjectCount.h"

int ObjectCount::count = 0;

void ObjectCount::showCount() {
	std::cout << count << std::endl;
}
ObjectCount::ObjectCount() {
	count++;
}
