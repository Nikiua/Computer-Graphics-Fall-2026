#pragma once

#include <citylab/CityLab.h>

#include "Animated.h"

namespace team20 {

// Aerial ladder of the fire truck, three nested levels with three joints moving together:
//   level 1  turntable   turns about the vertical axis        (joint 1, +-40 deg)
//   level 2  lower ladder lifts about the horizontal hinge    (joint 2, 15..55 deg)
//   level 3  extension   slides out along the ladder          (joint 3, 0..3 m)
// draw() must be called inside the truck's frame (origin on the ground, nose towards +z),
// so moving the truck moves the whole ladder with all its motions.
class LadderMotion : public Animated {
public:
    LadderMotion();

    void update(const citylab::Frame& frame) override;
    void draw() const override;
    void reset() override;

    // true: fold the ladder down onto the truck roof (smoothly); false: let it go back to its
    // normal working motion. Works from any pose, no jumps.
    void setStowed(bool stowed) { stowTarget_ = stowed; }

private:
    void applyPose();       // clock + stow blend -> joint values (state, written only here)
    void buildLists() const;  // static parts, compiled once on the first draw

    float clockS_ = 0.0f;
    bool stowTarget_ = false;
    float stowBlend_ = 0.0f;  // 0 = working motion, 1 = fully stowed
    float turnDeg_ = 0.0f;
    float liftDeg_ = 0.0f;
    float extendM_ = 0.0f;

    mutable bool built_ = false;
    mutable GLuint turntableList_ = 0;
    mutable GLuint lowerList_ = 0;
    mutable GLuint extensionList_ = 0;
    mutable GLuint basketList_ = 0;
};

}  // namespace team20
