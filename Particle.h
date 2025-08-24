#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include "GravitySimTypes.h"


class Particle : public sf::Drawable
{
public:
	Particle();
	virtual ~Particle();

	Vec mPos;
	Vec mVel;
	static const float mRadius;

	void OffsetPosition(Vec offset);
	void OffsetVelocity(Vec offset);

private:
	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
	sf::RectangleShape mShape;
};

