#pragma once

#include <citylab/CityLab.h>

namespace team20 {

// Two-storey command building with an entrance canopy and a rooftop helipad.
void drawCommandBuilding();

// Entrance door leaf, swung about its side hinge; drawn each frame.
void drawCommandDoorLeaf(float angleDeg);
}  // namespace team20