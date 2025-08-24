
////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include "GravitySimTypes.h"
#include "FrameRate.h"
#include "Particle.h"
#include "QuadTree.h"
#include <iostream>


int main()
{
    std::srand(static_cast<unsigned int>(std::time(NULL)));

    int numParticles = 100;
    const int gameWidth = 1024;
    const int gameHeight = 768;
    std::vector<Particle*> particles;

    sf::RenderWindow window(sf::VideoMode(gameWidth, gameHeight, 1), "SFML GavitySim", sf::Style::Titlebar | sf::Style::Close);
    window.setVerticalSyncEnabled(true);

    QuadTree quadTree(Vec(0, 0), Vec(gameWidth, gameHeight), 0, true);

    Vec centerPoint(gameWidth / 2, gameHeight / 2);
    for (int i = 0; i < numParticles; i++)
    {
        Particle* particle = new Particle();
        particle->mPos = Vec(randf(0, gameWidth), randf(0, gameHeight));
        Vec sub = centerPoint - particle->mPos;
        float distance = sqrtf(sub.x * sub.x + sub.y * sub.y);
        Vec normal = sub / distance;
        Vec rot(normal.y, -normal.x);
        float circVel = sqrtf(0.1 * GravConst / distance);
        Vec acc = circVel * rot;

        particle->mVel = acc;
        particles.push_back(particle);
    }

    sf::Font font;
    if (!font.loadFromFile("resources/sansation.ttf"))
        return EXIT_FAILURE;

    FrameRate frameRate;
    frameRate.SetParticleCount(numParticles);
    frameRate.SetFont(font);

    ParticleList result;

    sf::Clock clock;
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if ((event.type == sf::Event::Closed) || ((event.type == sf::Event::KeyPressed) && (event.key.code == sf::Keyboard::Escape)))
            {
                window.close();
                break;
            }
        }

        // Clear the window
        window.clear(sf::Color::Black);

        std::vector<Particle*>::iterator thisIter, thatIter;

        quadTree.clear();
        for (thisIter = particles.begin(); thisIter < particles.end(); thisIter++)
        {
            Particle* thisParticle = *thisIter;
            quadTree.insert(thisParticle);
        }

        float sigma = 10.f;
        for (thisIter = particles.begin(); thisIter < particles.end(); thisIter++) {
            Particle* thisParticle = *thisIter;
            quadTree.bhut(*thisParticle, sigma);
        }

        window.draw(quadTree);

        for (thisIter = particles.begin(); thisIter < particles.end(); thisIter++)
        {
            Particle* thisParticle = *thisIter;
            thisParticle->OffsetPosition(thisParticle->mVel);
            if (thisParticle->mPos.x < 0) {
                thisParticle->mPos.x = 0; thisParticle->mVel.x = -thisParticle->mVel.x;
            }
            else if (thisParticle->mPos.x > gameWidth) {
                thisParticle->mPos.x = gameWidth; thisParticle->mVel.x = -thisParticle->mVel.x;
            }

            if (thisParticle->mPos.y < 0) {
                thisParticle->mPos.y = 0; thisParticle->mVel.y = -thisParticle->mVel.y;
            }
            else if (thisParticle->mPos.y > gameHeight) {
                thisParticle->mPos.y = gameHeight; thisParticle->mVel.y = -thisParticle->mVel.y;
            }

            window.draw(*thisParticle);
        }

        float delta = clock.restart().asSeconds();
        frameRate.AddDelta(delta);
        frameRate.PrepMessage();
        window.draw(frameRate);
        window.display();
    }

    return EXIT_SUCCESS;
}
