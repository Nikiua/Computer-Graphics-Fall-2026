#pragma once

#include <citylab/CityLab.h>

namespace team20 {

// Ring of trees along the back, left and right plot edges (gate side stays open).
void drawTrees(const citylab::PlotInfo& plot);
// Street lamps at a constant spacing beside the entry sidewalk.
void drawStreetLamps();
// Staff parking lot with cars, plus planters around the lawns.
void drawLandscape();

}  // namespace team20
