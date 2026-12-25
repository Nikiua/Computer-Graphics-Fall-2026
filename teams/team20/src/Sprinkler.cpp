#include "Sprinkler.h"
#include "Layout.h"

#include <cmath>

namespace team20 {

using namespace citylab;

namespace {

constexpr float PI = 3.14159265f;

// Position of the nozzle in plot metres
constexpr float SPRAY_X = 29.0f;
constexpr float SPRAY_Z = 32.0f;
constexpr float NOZZLE_Y = 1.4f; // top of the bowl

// Emitter ranges
constexpr int POOL_SIZE = 250;
constexpr float EMIT_RATE = 120.0f;    // particles per second
constexpr float SPEED_MIN = 7.0f;      // m/s
constexpr float SPEED_MAX = 9.0f;
constexpr float ELEVATION_MIN = 70.0f;  // degrees above the ground
constexpr float ELEVATION_MAX = 82.0f;
constexpr float LIFE_MIN = 1.2f;       // s
constexpr float LIFE_MAX = 2.0f;
constexpr float MAX_STEP = 0.05f;      // s, caps the first long frame

// Accelerations (m/s^2) and drag
constexpr float GRAVITY = -9.8f;
constexpr float WIND_X = 1.2f;
constexpr float WIND_Z = 0.4f;
constexpr float DRAG = 0.35f;          // 1/s

// Look
constexpr float SIZE_START = 0.20f;    // m
constexpr float SIZE_END = 0.06f;
constexpr float COLOR_START[3] = {0.80f, 0.92f, 1.00f};
constexpr float COLOR_END[3] = {0.20f, 0.50f, 0.85f};

// Stand
constexpr float STAND_W = 1.0f;
constexpr float STAND_H = 0.3f;
constexpr float PIPE_R = 0.08f;
constexpr int PIPE_SLICES = 8;
constexpr unsigned SEED = 12345u;

//pool
constexpr float POOL_R = 3.2f;
constexpr float POOL_WALL_H = 0.5f;
constexpr float POOL_WALL_T = 0.35f;
constexpr float POOL_WATER_Y = POOL_WALL_H + 0.02f;
constexpr float PEDESTAL_R = 0.35f;
constexpr float PEDESTAL_H = 1.0f;
constexpr float BOWL_R = 1.1f;
constexpr float BOWL_H = 0.3f;
constexpr int POOL_SLICES = 24;
constexpr int RIM_RINGS = 24;
constexpr int RIM_SIDES = 8;
constexpr Color POOL_STONE = {0.80f, 0.76f, 0.66f};
constexpr Color POOL_WATER = {0.15f, 0.45f, 0.80f};

}  // namespace

Sprinkler::Sprinkler() : particles_(POOL_SIZE), rng_(SEED) { reset(); }

float Sprinkler::uniform(float lo, float hi) {
    return std::uniform_real_distribution<float>(lo, hi)(rng_);
}

// New particle: random direction, speed and life from the emitter ranges.
void Sprinkler::spawn(Particle& p) {
    const float azimuth = uniform(0.0f, 2.0f * PI);
    const float elevation = uniform(ELEVATION_MIN, ELEVATION_MAX) * PI / 180.0f;
    const float speed = uniform(SPEED_MIN, SPEED_MAX);
    p.x = SPRAY_X;
    p.y = NOZZLE_Y;
    p.z = SPRAY_Z;
    p.vx = speed * std::cos(elevation) * std::cos(azimuth);
    p.vy = speed * std::sin(elevation);
    p.vz = speed * std::cos(elevation) * std::sin(azimuth);
    p.age = 0.0f;
    p.life = uniform(LIFE_MIN, LIFE_MAX);
}

void Sprinkler::reset() {
    rng_.seed(SEED);
    emitCarry_ = 0.0f;
    for (Particle& p : particles_) {
        p.age = 1.0f;
        p.life = 0.0f;  // free slot
    }
}

void Sprinkler::update(const Frame& frame) {
    const float dt = frame.dt > MAX_STEP ? MAX_STEP : frame.dt;

    // Euler step: v += a dt, x += v dt, with a = gravity + wind - drag * v
    for (Particle& p : particles_) {
        if (p.age >= p.life) continue;
        const float ax = WIND_X - DRAG * p.vx;
        const float ay = GRAVITY - DRAG * p.vy;
        const float az = WIND_Z - DRAG * p.vz;
        p.vx += ax * dt;
        p.vy += ay * dt;
        p.vz += az * dt;
        p.x += p.vx * dt;
        p.y += p.vy * dt;
        p.z += p.vz * dt;
        p.age += dt;
        if (p.y < POOL_WATER_Y && std::hypot(p.x - SPRAY_X, p.z - SPRAY_Z) < POOL_R) p.age = p.life;
        else if (p.y < 0.0f) p.age = p.life;  // hit the ground
    }

    // Reuse dead slots for new particles at a steady rate
    emitCarry_ += EMIT_RATE * dt;
    for (Particle& p : particles_) {
        if (emitCarry_ < 1.0f) break;
        if (p.age >= p.life) {
            spawn(p);
            emitCarry_ -= 1.0f;
        }
    }
    if (emitCarry_ > 1.0f) emitCarry_ = 1.0f;  // pool full: do not store a backlog
}

void Sprinkler::draw() const {
        // Basin wall, rim and water
    glColor3f(POOL_STONE.r, POOL_STONE.g, POOL_STONE.b);
    glPushMatrix();
    glTranslatef(SPRAY_X, 0.0f, SPRAY_Z);
    citylab::shapes::cylinder(POOL_R + POOL_WALL_T * 0.5f, POOL_WALL_H, POOL_SLICES);
    glTranslatef(0.0f, POOL_WALL_H, 0.0f);
    citylab::shapes::torus(POOL_R + POOL_WALL_T * 0.5f, POOL_WALL_T * 0.5f, RIM_RINGS, RIM_SIDES);
    glPopMatrix();

    glColor3f(POOL_WATER.r, POOL_WATER.g, POOL_WATER.b);
    glPushMatrix();
    glTranslatef(SPRAY_X, POOL_WATER_Y, SPRAY_Z);
    citylab::shapes::disk(POOL_R, POOL_SLICES);
    glPopMatrix();

    // Pedestal and bowl in the middle
    glColor3f(POOL_STONE.r, POOL_STONE.g, POOL_STONE.b);
    glPushMatrix();
    glTranslatef(SPRAY_X, POOL_WATER_Y, SPRAY_Z);
    citylab::shapes::cylinder(PEDESTAL_R, PEDESTAL_H, POOL_SLICES);
    glTranslatef(0.0f, PEDESTAL_H, 0.0f);
    citylab::shapes::cylinder(BOWL_R, BOWL_H, POOL_SLICES);
    glPopMatrix();
    // Particles: size and colour follow the age
    for (const Particle& p : particles_) {
        if (p.age >= p.life) continue;
        const float t = p.age / p.life;
        const float size = SIZE_START + (SIZE_END - SIZE_START) * t;
        glColor3f(COLOR_START[0] + (COLOR_END[0] - COLOR_START[0]) * t,
                  COLOR_START[1] + (COLOR_END[1] - COLOR_START[1]) * t,
                  COLOR_START[2] + (COLOR_END[2] - COLOR_START[2]) * t);
        glPushMatrix();
        glTranslatef(p.x, p.y, p.z);
        citylab::shapes::box(size, size, size);
        glPopMatrix();
    }
}

}  // namespace team20