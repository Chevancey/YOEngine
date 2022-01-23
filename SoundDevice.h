#pragma once
#include <AL/alc.h>
#include <AL/al.h>
#include <iostream>

class SoundDevice 
{
public:
	static SoundDevice* get();
private:
	SoundDevice();
	~SoundDevice();

	ALCdevice* p_ALCDevice;
	ALCcontext* p_ALCContext;
};
