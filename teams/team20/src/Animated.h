#pragma once

#include <citylab/CityLab.h>

namespace team20 {

// Common shape of every animated element; MyZone owns them and calls these.
class Animated {
public:
    virtual ~Animated() = default;
    virtual void update(const citylab::Frame& frame) = 0;
    virtual void draw() const = 0;
    virtual void reset() = 0;
    virtual void onKey(int key) { (void)key; }
};

}  // namespace team20