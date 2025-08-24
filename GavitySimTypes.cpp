#include "GravitySimTypes.h"

float randf(float low, float high)
{
    return low + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (high - low)));
}

float inverse_rsqrt(float number)
{
    const float threehalfs = 1.5F;

    float x2 = number * 0.5F;
    float y = number;

    // evil floating point bit level hacking
    long i = *(long*)&y;

    // value is pre-assumed
    i = 0x5f3759df - (i >> 1);
    y = *(float*)&i;

    // 1st iteration
    y = y * (threehalfs - (x2 * y * y));

    // 2nd iteration, this can be removed
    // y = y * ( threehalfs - ( x2 * y * y ) );

    return y;
}


/*
        size_t totSearchResult = 0;
        size_t particleCount = 0;
        float avgSearchResult = 0.0f;
        for (thisIter = particles.begin(); thisIter < particles.end(); thisIter++) {
            result.clear();
            Particle* thisParticle = *thisIter;
            quadTree.search(result, thisParticle->mPos, 20.0f);
            totSearchResult += result.size();
            particleCount++;

            for (thatIter = result.begin(); thatIter < result.end(); thatIter++) {
                Particle* thatParticle = *thatIter;
                if (thisParticle != thatParticle)
                {
                    // n^2 time
                    Vec sub = thatParticle->mPos - thisParticle->mPos;
                    float length = sqrtf(sub.x * sub.x + sub.y * sub.y);
                    if (length > .1f)
                    {
                        Vec normal = sub / length;
                        Vec acc = GravConst * normal / (length * length);
                        thisParticle->OffsetVelocity(acc);
                    }
                }
                //std::cout << "result- (" << thatParticle->mPos.x << "," << thatParticle->mPos.y << ")" << std::endl;
            }
        }

        avgSearchResult = totSearchResult / (float)particleCount;
        totSearchResult = 0;
        particleCount = 0;
*/
//for (thisIter = particles.begin(); thisIter < particles.end(); thisIter++)
//{
//    Particle* thisParticle = *thisIter;
//    for (thatIter = particles.begin(); thatIter < particles.end(); thatIter++)
//    {
//        Particle* thatParticle = *thatIter;
//        if (thisParticle != thatParticle)
//        {
//            // n^2 time
//            Vec sub = thatParticle->mPos - thisParticle->mPos;
//            float length = sqrtf(sub.x * sub.x + sub.y * sub.y);
//            if (length > 3.0f)
//            {
//                length = fmaxf(length, 10.0f);
//                Vec normal = sub / length;
//                Vec acc = 10.0f * normal / (length * length);
//                thisParticle->OffsetVelocity(acc);
//            }
//        }
//    }
//}
