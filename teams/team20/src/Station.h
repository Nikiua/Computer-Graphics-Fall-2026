#pragma once

#include <citylab/CityLab.h>

namespace team20 {

// Two-storey fire station with bays, windows and an office door.
void drawStation();

// Moving parts, drawn each frame in the station frame.
void drawOfficeDoorLeaf(float angleDeg);          // door swung about its hinge
void drawBayDoorLeaf(int index, float openFraction);  // roll-up door, 0 = closed

}  // namespace team20