#include "FrameRate.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cmath>
#include <ctime>
#include <cstdlib>


FrameRate::FrameRate() :
	mFrameCount(0),
	mFrameTime(0),
	mFramesPerSec(0),
	mParticleCount(0)
{
	memset(mBuffer, 0, sizeof(mBuffer));
	mFrameRateMessage.setCharacterSize(12);
	mFrameRateMessage.setPosition(0.f, 0.f);
	mFrameRateMessage.setFillColor(sf::Color::White);
}

FrameRate::~FrameRate()
{
}

void FrameRate::SetFont(const sf::Font& font)
{
	mFrameRateMessage.setFont(font);
}

void FrameRate::SetParticleCount(int count)
{
	mParticleCount = count;
}

void FrameRate::AddDelta(float delta)
{
	mFrameTime += delta;
	mFrameCount++;
	if (mFrameTime > 1.0f)
	{
		mFramesPerSec = mFrameCount / mFrameTime;
		mFrameTime = 0;
		mFrameCount = 0;
	}
}
void FrameRate::SetAvgSearchResult(float avgSearchResult)
{
	mAvgSearchResult = avgSearchResult;
}

void FrameRate::PrepMessage()
{
//	sprintf_s(mBuffer, "Particles: %d\tFrame Rate: %0.f\tAvg Tree Search Result: %0.f", mParticleCount, mFramesPerSec, mAvgSearchResult);
	sprintf_s(mBuffer, "Particles: %d\tFrame Rate: %0.f", mParticleCount, mFramesPerSec);
	mFrameRateMessage.setString(mBuffer);
}


void FrameRate::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	target.draw(mFrameRateMessage, states);
}

