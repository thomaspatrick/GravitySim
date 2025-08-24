#include "QuadTree.h"
//#include <iostream>

int QuadTree::sMaxQuadParticles = 4;
bool QuadTree::sDrawFrames = true;

QuadTree::QuadTree(Vec topL, Vec botR, int level, bool isRootTree)
{
    mParticles = NULL;
    mIsRootTree = isRootTree;
    mTopLeftTree = NULL;
    mTopRightTree = NULL;
    mBotLeftTree = NULL;
    mBotRightTree = NULL;
    mTopLeft = topL;
    mBotRight = botR;
    mLevel = level;
    mTotalMass = 0;
}

QuadTree::~QuadTree()
{
    delete mTopLeftTree;
    delete mTopRightTree;
    delete mBotLeftTree;
    delete mBotRightTree;
}


void CalcCenter(ParticleList* particles, Vec& centerPoint, float& totalMass, int& count)
{
    totalMass = 0;
    count = 0;

    std::vector<Particle*>::iterator iter;
    for (iter = particles->begin(); iter < particles->end(); iter++) {
        Particle* each = *iter;
        centerPoint += each->mPos;
        totalMass += 1.0f;
        count++;
    }
    centerPoint.x = centerPoint.x / (float)count;
    centerPoint.y = centerPoint.y / (float)count;
}

void QuadTree::insert(Particle* particle)
{
    if (particle == NULL)
        return;

    // reject nodes we can't contain
    if (!inBoundary(particle->mPos) && !mIsRootTree)
        return;

    if (mParticles == NULL)
        mParticles = new ParticleList();

    bool isLeaf = !mTopLeftTree && !mTopRightTree && !mBotLeftTree && !mBotRightTree;
    if (mParticles->size() <= sMaxQuadParticles && isLeaf) {
        mParticles->push_back(particle);
        int count = 0;
        CalcCenter(mParticles, mCenterOfGravity, mTotalMass, count);
    }
    else {
        std::vector<Particle*>::iterator iter;
        for (iter = mParticles->begin(); iter < mParticles->end(); iter++) {
            insertImpl(*iter);
        }
        delete mParticles; mParticles = NULL;
        insertImpl(particle);
        mCenterOfGravity.x = mCenterOfGravity.y = 0;
        mTotalMass = 0;
        int quadCount = 0;
        if (mTopLeftTree) {
            mTotalMass += mTopLeftTree->mTotalMass;
            Vec weight = mTopLeftTree->mCenterOfGravity * mTopLeftTree->mTotalMass;
            mCenterOfGravity += weight;
            quadCount++;
        }
        if (mTopRightTree) {
            mTotalMass += mTopRightTree->mTotalMass;
            Vec weight = mTopRightTree->mCenterOfGravity * mTopRightTree->mTotalMass;
            mCenterOfGravity += weight;
            quadCount++;
        }
        if (mBotLeftTree) {
            mTotalMass += mBotLeftTree->mTotalMass;
            Vec weight = mBotLeftTree->mCenterOfGravity * mBotLeftTree->mTotalMass;
            mCenterOfGravity += weight;
            quadCount++;
        }
        if (mBotRightTree) {
            mTotalMass += mBotRightTree->mTotalMass;
            Vec weight = mBotRightTree->mCenterOfGravity * mBotRightTree->mTotalMass;
            mCenterOfGravity += weight;
            quadCount++;
        }
        mCenterOfGravity.x = mCenterOfGravity.x / mTotalMass;
        mCenterOfGravity.y = mCenterOfGravity.y / mTotalMass;
    }
}

void QuadTree::insertImpl(Particle* particle) {
    Vec midPoint((mTopLeft.x + mBotRight.x) / 2, (mTopLeft.y + mBotRight.y) / 2);

    if (midPoint.x >= particle->mPos.x) {
        // left half
        if (midPoint.y >= particle->mPos.y) {
            // top left quad
            if (mTopLeftTree == NULL)
                mTopLeftTree = new QuadTree(mTopLeft, midPoint, mLevel + 1);
            mTopLeftTree->insert(particle);
        }
        else {
            // bottom left quad
            if (mBotLeftTree == NULL)
                mBotLeftTree = new QuadTree(Vec(mTopLeft.x, midPoint.y), Vec(midPoint.x, mBotRight.y), mLevel + 1);
            mBotLeftTree->insert(particle);
        }
    }
    else {
        // right half
        if (midPoint.y >= particle->mPos.y) {
            // top right quad
            if (mTopRightTree == NULL)
                mTopRightTree = new QuadTree(Vec(midPoint.x, mTopLeft.y), Vec(mBotRight.x, midPoint.y), mLevel + 1);
            mTopRightTree->insert(particle);
        }
        else {
            // bottom right quad
            if (mBotRightTree == NULL)
                mBotRightTree = new QuadTree(midPoint, mBotRight, mLevel + 1);
            mBotRightTree->insert(particle);
        }
    }
}

void QuadTree::bhut(Particle& particle, float sigma)
{
    float width = mBotRight.x - mTopLeft.x;
    Vec sub = mCenterOfGravity - particle.mPos;
    float invDistance = inverse_rsqrt(sub.x * sub.x + sub.y * sub.y); // 1.0f / sqrtf(sub.x * sub.x + sub.y * sub.y);
    float ratio = width * invDistance;
    if (ratio < sigma) {
        // use average center of mass in this node
        // and don't decend into subquads
        Vec normal = sub * invDistance;
        Vec acc = GravConst * normal * invDistance * invDistance;
        particle.OffsetVelocity(acc);
    }
    else if (mParticles && !mParticles->empty()) {
        std::vector<Particle*>::iterator iter;
        for (iter = mParticles->begin(); iter < mParticles->end(); iter++) {
            Particle* p = *iter;
            if (p != &particle)
            {
                Vec sub = particle.mPos - p->mPos;
                float invDistance = inverse_rsqrt(sub.x * sub.x + sub.y * sub.y); // 1.0f / sqrtf(sub.x * sub.x + sub.y * sub.y);
                Vec normal = sub * invDistance;
                Vec acc = GravConst * normal * invDistance * invDistance;
                particle.OffsetVelocity(acc);
            }
        }
    }
    else  {
        // this quad is too close to approximate with center of mass
        // instead search into subtrees
        if (mTopLeftTree) mTopLeftTree->bhut(particle, sigma);
        if (mTopRightTree) mTopRightTree->bhut(particle, sigma);
        if (mBotLeftTree) mBotLeftTree->bhut(particle, sigma);
        if (mBotRightTree) mBotRightTree->bhut(particle, sigma);
    }
}

// Find a node in a quadtree
bool QuadTree::search(ParticleList& result, Vec p, float radius)
{
    // Current quad cannot contain it
    //if (!inBoundary(p, radius) && !mIsRootTree)
       // return false;

    // return a leaf node, if found
    if (mParticles != NULL) {
        result.insert(result.begin(), mParticles->begin(), mParticles->end());
        return true;
    }

    bool found = false;

    Vec midPoint((mTopLeft.x + mBotRight.x) / 2, (mTopLeft.y + mBotRight.y) / 2);

    Vec tlBounds(p.x - radius, p.y - radius);
    Vec brBounds(p.x + radius, p.y + radius);

    bool touchLeft = midPoint.x > tlBounds.x;
    bool touchTop = midPoint.y > tlBounds.y;
    bool touchRight = midPoint.x <= brBounds.x;
    bool touchBot = midPoint.y <= brBounds.y; 

    if (touchTop && touchLeft) {
        if (mTopLeftTree != NULL)
            found &= mTopLeftTree->search(result, p, radius);
    }
    if (touchTop && touchRight) {
        if (mTopRightTree != NULL)
            found &= mTopRightTree->search(result, p, radius);
    }
    if (touchBot && touchLeft) {
        if (mBotLeftTree != NULL)
            found &= mBotLeftTree->search(result, p, radius);
    }
    if (touchBot && touchRight) {
        if (mBotRightTree != NULL)
            found &= mBotRightTree->search(result, p, radius);
    }

    return found;
};

// Check if current quadtree contains the point
bool QuadTree::inBoundary(Vec p, float radius)
{
    return ((p.x - radius) >= mTopLeft.x && (p.x + radius) <= mBotRight.x
        && (p.y - radius) >= mTopLeft.y && (p.y + radius) <= mBotRight.y);
}

void QuadTree::clear()
{
    delete mParticles; mParticles = NULL;

    delete mTopLeftTree; mTopLeftTree = NULL;
    delete mTopRightTree; mTopRightTree = NULL;
    delete mBotLeftTree; mBotLeftTree = NULL;
    delete mBotRightTree; mBotRightTree = NULL;
}

void QuadTree::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    if (sDrawFrames) {
        sf::RectangleShape rectShape;
        rectShape.setOutlineColor(sf::Color::Cyan);
        rectShape.setFillColor(sf::Color::Black);
        rectShape.setOutlineThickness(1);
        rectShape.setPosition(mTopLeft);
        rectShape.setSize(mBotRight - mTopLeft);
        target.draw(rectShape, states);
    }
    if (mTopLeftTree) mTopLeftTree->draw(target, states);
    if (mTopRightTree) mTopRightTree->draw(target, states);
    if (mBotLeftTree) mBotLeftTree->draw(target, states);
    if (mBotRightTree) mBotRightTree->draw(target, states);
}



