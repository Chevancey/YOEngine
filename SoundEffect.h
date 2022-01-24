#pragma once
#include <AL\al.h>
#include <vector>
class SoundEffect
{
public:
	static SoundEffect* get();

	ALuint addSoundEffect(const char* filename);
	bool removeSoundEffect(const ALuint& buffer);

private:
	SoundEffect();
	~SoundEffect();

	std::vector<ALuint> p_SoundEffectBuffers;
};
