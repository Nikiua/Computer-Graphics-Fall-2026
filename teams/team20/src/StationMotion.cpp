#include "StationMotion.h"
#include "CommandBuilding.h"
#include <cmath>

#include "Layout.h"
#include "MotionData.h"
#include "Station.h"

namespace team20 {

namespace {

// Open fraction (0 closed, 1 open) of bay door `index` at time t.
float bayOpenFraction(float t, int index) {
    const float start = BAY_FIRST_DELAY + static_cast<float>(index) * BAY_STAGGER;
    const float u = std::fmod(t, BAY_CYCLE) - start;
    if (u <= 0.0f) return 0.0f;
    if (u < BAY_OPEN_DURATION) return smoothstep(u / BAY_OPEN_DURATION);
    if (u < BAY_OPEN_DURATION + BAY_HOLD_OPEN) return 1.0f;
    const float v = u - BAY_OPEN_DURATION - BAY_HOLD_OPEN;
    if (v < BAY_CLOSE_DURATION) return 1.0f - smoothstep(v / BAY_CLOSE_DURATION);
    return 0.0f;
}

}  // namespace

void OfficeDoorMotion::update(const citylab::Frame& frame) { now_ = frame.time; }

void OfficeDoorMotion::draw() const { drawOfficeDoorLeaf(angle_.valueAt(now_)); }

void OfficeDoorMotion::reset() {
    angle_.reset(0.0f);
    open_ = false;
    now_ = 0.0f;
}

// A new press starts from the current angle, so the door never jumps.
void OfficeDoorMotion::onKey(int key) {
    if (key != OFFICE_DOOR_KEY) return;
    open_ = !open_;
    angle_.setTarget(open_ ? OFFICE_DOOR_ANGLE : 0.0f, now_, OFFICE_DOOR_DURATION);
}

void BayDoorMotion::update(const citylab::Frame& frame) { now_ = frame.time; }

void BayDoorMotion::draw() const {
    for (int i = 0; i < BAY_COUNT; ++i) drawBayDoorLeaf(i, bayOpenFraction(now_, i));
}

void BayDoorMotion::reset() { now_ = 0.0f; }
void CommandDoorMotion::update(const citylab::Frame& frame) { now_ = frame.time; }

void CommandDoorMotion::draw() const { drawCommandDoorLeaf(angle_.valueAt(now_)); }

void CommandDoorMotion::reset() {
    angle_.reset(0.0f);
    open_ = false;
    now_ = 0.0f;
}

// A new press starts from the current angle, so the door never jumps.
void CommandDoorMotion::onKey(int key) {
    if (key != COMMAND_DOOR_KEY) return;
    open_ = !open_;
    angle_.setTarget(open_ ? COMMAND_DOOR_ANGLE : 0.0f, now_, COMMAND_DOOR_DURATION);
}
}  // namespace team20