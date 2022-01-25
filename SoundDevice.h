#pragma once

#include <AL/alc.h>
#include <AL/al.h>
#include <iostream>
#include <vector>

#include "Entity.h"

class SoundDevice : public Entity
{
public:

	static SoundDevice* get();
	static void Init();

	// Spacial Functions
	glm::vec3 getOrientation();
	float getGain();
	
	void SetAttunation(int key);
	void SetOrientation(glm::vec3 at, glm::vec3 up);
	void SetGain(const float& val);
	void Update();


private:
	SoundDevice();
	~SoundDevice();


	ALCdevice* p_ALCDevice;
	ALCcontext* p_ALCContext;
};
