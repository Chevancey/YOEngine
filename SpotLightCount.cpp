#include "SpotLightCount.h"

int SpotLightCount::countSpot = 0;

void SpotLightCount::showCount() {
	std::cout << countSpot << std::endl;
}

int SpotLightCount::getSpotCount() {
	return countSpot;
}

SpotLightCount::SpotLightCount() {
	countSpot++;
}
