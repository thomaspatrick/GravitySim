#pragma once
#include "GravitySimTypes.h"
#include "Particle.h"

typedef std::vector<Particle*> ParticleList;

class QuadTree : public sf::Drawable
{
public:
	QuadTree(Vec topL, Vec botR, int level, bool isRootTree = false);
	virtual ~QuadTree();

	void insert(Particle*);
	void clear();
	bool inBoundary(Vec pos, float radius = 0.0f);
	bool search(ParticleList& result, Vec pos, float radius);
	void bhut(Particle& particle, float sigma);

private:
	static int sMaxQuadParticles;
	static bool sDrawFrames;
	int mLevel;
	bool mIsRootTree;
	Vec mTopLeft;
	Vec mBotRight;
	ParticleList* mParticles;
	QuadTree* mTopLeftTree;
	QuadTree* mTopRightTree;
	QuadTree* mBotLeftTree;
	QuadTree* mBotRightTree;

	Vec   mCenterOfGravity;
	float mTotalMass;

	void insertImpl(Particle* particle);

	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
};
