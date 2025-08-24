#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cmath>
#include <ctime>
#include <cstdlib>

#pragma once

#define FR_MAX_BUFFER 255

class FrameRate : public sf::Drawable
{
public:
	FrameRate();
	virtual ~FrameRate();

	void SetFont(const sf::Font& font);
	void SetParticleCount(int);
	void AddDelta(float);
	void SetAvgSearchResult(float);
	void PrepMessage();

private:
	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;

	char mBuffer[FR_MAX_BUFFER];
    sf::Text mFrameRateMessage;
	int mParticleCount;
	unsigned long mFrameCount;
	float mFrameTime;
	float mFramesPerSec;
	float mAvgSearchResult;
};

