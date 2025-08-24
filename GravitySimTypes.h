#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cmath>
#include <ctime>
#include <cstdlib>

typedef sf::Vector2f Vec;
static const float GravConst = 100.f; // (float)6.6743e-11;

float randf(float low, float high);

float inverse_rsqrt(float number);