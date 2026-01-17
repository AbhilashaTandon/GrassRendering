#ifndef RAND_H
#define RAND_H

#include <random>

typedef std::mt19937 MyRNG; // the Mersenne Twister with a popular choice of parameters
uint32_t seed_val = 42;     // populate somehow

MyRNG rng; // e.g. keep onue global instance (per thread)

void initialize()
{
    rng.seed(seed_val);
}

std::normal_distribution<double> rand_shift(0., .05);

std::normal_distribution<float> rand_tilt(0.f, .25f);

std::normal_distribution<float> rand_height(.1f, .1f);

#endif