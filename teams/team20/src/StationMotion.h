#pragma once

#include "Animated.h"
#include "Easing.h"

namespace team20 {

// Office door that swings about its hinge when the viewer presses the key.
class OfficeDoorMotion : public Animated {
public:
    void update(const citylab::Frame& frame) override;
    void draw() const override;
    void reset() override;
    void onKey(int key) override;

private:
    EasedValue angle_;  // degrees about the hinge
    bool open_ = false;
    float now_ = 0.0f;  // time of the last update, seconds
};

// Roll-up doors of the engine bays, opening one after another on a cycle.
class BayDoorMotion : public Animated {
public:
    void update(const citylab::Frame& frame) override;
    void draw() const override;
    void reset() override;

private:
    float now_ = 0.0f;
};

// Entrance door of the command building, opened with a key.
class CommandDoorMotion : public Animated {
public:
    void update(const citylab::Frame& frame) override;
    void draw() const override;
    void reset() override;
    void onKey(int key) override;

private:
    EasedValue angle_;
    bool open_ = false;
    float now_ = 0.0f;
};
}  // namespace team20