#include "Particle.h"


const Vec tinySize(1, 1);

// all particles are 1 meter radius
const float Particle::mRadius = 10.0f;

Particle::Particle() :
	mPos(0,0),
	mVel(0,0)
{
	mShape.setSize(tinySize);
    mShape.setFillColor(sf::Color::White);
    mShape.setOrigin(.5f,.5f);
}

Particle::~Particle()
{
}

void Particle::OffsetPosition(Vec offset)
{
	mPos += offset;
	mShape.setPosition(mPos);
}

void Particle::OffsetVelocity(Vec offset)
{
	mVel += offset;
}

void Particle::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	target.draw(mShape, states);
}
