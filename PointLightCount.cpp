#include "PointLightCount.h"


int PointLightCount::countPoint = 0;

void PointLightCount::showCount() {
	std::cout << countPoint << std::endl;
}

int PointLightCount::getPointCount() {
	return countPoint;
}

PointLightCount::PointLightCount() {
	countPoint++;
}
