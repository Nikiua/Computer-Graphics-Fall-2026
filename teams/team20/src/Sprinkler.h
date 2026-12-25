#pragma once

#include <random>
#include <vector>

#include "Animated.h"

namespace team20 {

// Water jet from a hose test stand: particles under gravity, wind and drag.
class Sprinkler : public Animated {
public:
    Sprinkler();
    void update(const citylab::Frame& frame) override;
    void draw() const override;
    void reset() override;

private:
    struct Particle {
        float x, y, z;
        float vx, vy, vz;
        float age;
        float life;  // seconds; age >= life means the slot is free
    };

    void spawn(Particle& p);
    float uniform(float lo, float hi);

    std::vector<Particle> particles_;
    std::mt19937 rng_;
    float emitCarry_ = 0.0f;
};

}  // namespace team20