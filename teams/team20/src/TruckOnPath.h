#pragma once

#include <citylab/CityLab.h>

#include "Animated.h"
#include "LadderMotion.h"

namespace team20 {

namespace pathdetail {

constexpr int TABLE_STEPS = 256;  // steps in the length table
constexpr int MAX_CURVES = 4;

struct Point2 {
    float x;
    float z;
};

// One cubic bezier. cum[i] is the length from the start up to t = i / TABLE_STEPS.
struct Curve {
    Point2 p[4];
    float cum[TABLE_STEPS + 1];
    float length;
};

// A few curves one after another (C1 at the joints).
struct Route {
    Curve curve[MAX_CURVES];
    int count;
    float length;
};

}  // namespace pathdetail

class TruckOnPath : public Animated {
public:
    TruckOnPath();

    void update(const citylab::Frame& frame) override;
    void draw() const override;
    void reset() override;
    void onKey(int key) override;

    // true when the middle bay door should be open
    bool bayDoorWanted() const;

private:
    enum class Phase {
        Parked,
        Driving,         // going to the gate and back
        Holding,         // stopped before backing up
        Reversing,       // backing into the stall
        GaragePrep,      // ladder folds and door opens
        GarageIn,        // driving into the station
        Garaged,         // inside
        GarageExitPrep,  // door opens again
        GarageOut        // backing out to the stall
    };

    void placeTruck();  // works out x_, z_ and headingDeg_ from the phase
    void drawPathOverlay() const;
    void drawGarageDoor() const;
    void buildBodyList() const;

    pathdetail::Route out_;   // stall, gate, U-turn, back to point C
    pathdetail::Route back_;  // stall to C (the truck drives it backwards)
    pathdetail::Route in_;    // stall, C, then straight into the bay
    float driveDurationS_ = 0.0f;
    float reverseDurationS_ = 0.0f;
    float garageInDurationS_ = 0.0f;
    float garageOutDurationS_ = 0.0f;
    float doorEnterDistM_ = 0.0f;   // distance on in_ where the nose reaches the door
    float doorInsideDistM_ = 0.0f;  // distance on in_ where the truck is fully inside
    float routeDistM_ = 0.0f;       // how far along in_ the truck is
    float doorOpen_ = 0.0f;         // 0 closed, 1 fully open

    Phase phase_ = Phase::Parked;
    float phaseTimeS_ = 0.0f;
    float x_ = 0.0f;
    float z_ = 0.0f;
    float headingDeg_ = 0.0f;
    bool showPath_ = false;

    LadderMotion ladder_;

    mutable bool bodyBuilt_ = false;  // body display list is made on the first draw
    mutable GLuint bodyList_ = 0;
};

}  // namespace team20