#include "Ground.h"

#include "Layout.h"

namespace team20 {

using namespace citylab;

namespace {

// Flat rectangle centred at (cx, cz) with size w (x) by d (z).
void rect(float cx, float cz, float w, float d, float y) {
    glPushMatrix();
    glTranslatef(cx, y, cz);
    shapes::plane(w, d);
    glPopMatrix();
}

// Flat rectangle from its corners (x0 < x1, z0 < z1).
void rectCorners(float x0, float z0, float x1, float z1, float y) {
    rect((x0 + x1) * 0.5f, (z0 + z1) * 0.5f, x1 - x0, z1 - z0, y);
}

}  // namespace

void drawGround(const PlotInfo& plot) {
    const float gateZ = plot.depth * 0.5f;  // front edge, the gate side

    // Lawn over the whole plot
    glColor3f(0.36f, 0.50f, 0.24f);
    rect(0.0f, 0.0f, plot.width, plot.depth, GRASS_Y);

    // Asphalt apron
    glColor3f(0.22f, 0.22f, 0.24f);
    rectCorners(APRON_X0, APRON_BACK_Z, APRON_X1, gateZ, ASPHALT_Y);

    // Sidewalks, lighter than the asphalt
    glColor3f(0.60f, 0.52f, 0.40f);    // Gate to the branch
    rectCorners(ENTRY_PATH_X - PATH_HALF, BRANCH_Z - PATH_HALF,
                ENTRY_PATH_X + PATH_HALF, gateZ, PATH_Y);
    // Branch from the office (west) to the tower and yard (east)
    rectCorners(OFFICE.x - PATH_HALF, BRANCH_Z - PATH_HALF,
                TOWER.x + PATH_HALF, BRANCH_Z + PATH_HALF, PATH_Y);
    // Branch to the office door
    rectCorners(OFFICE_DOOR_X - PATH_HALF, APRON_BACK_Z,
                OFFICE_DOOR_X + PATH_HALF, BRANCH_Z, PATH_Y);
    // Stubs from the branch to the office, the tower platform (north of the branch)
    // and the training yard (south of the branch)
    rectCorners(OFFICE.x - PATH_HALF, OFFICE_FRONT_Z,
                OFFICE.x + PATH_HALF, BRANCH_Z, PATH_Y);
    rectCorners(TOWER.x - PATH_HALF, TOWER_FRONT_Z,
                TOWER.x + PATH_HALF, BRANCH_Z, PATH_Y);
    rectCorners(TRAINING_YARD.x - PATH_HALF, BRANCH_Z,
                TRAINING_YARD.x + PATH_HALF, YARD_BACK_Z, PATH_Y);

    // Dashed centre line
    glColor3f(0.95f, 0.95f, 0.95f);
    for (float z = APRON_BACK_Z + MARKING_MARGIN; z < gateZ - MARKING_MARGIN;
         z += DASH_PERIOD) {
        rectCorners(CENTER_LINE_X - LINE_WIDTH * 0.5f, z,
                    CENTER_LINE_X + LINE_WIDTH * 0.5f, z + DASH_LENGTH, MARKING_Y);
    }

    // Parking stall lines along the left edge of the apron
    glColor3f(0.95f, 0.85f, 0.20f);
    const float firstStallZ = APRON_BACK_Z + MARKING_MARGIN;
    for (int i = 0; i < STALL_COUNT; ++i) {
        const float z = firstStallZ + static_cast<float>(i) * STALL_PITCH;
        rectCorners(APRON_X0, z - LINE_WIDTH * 0.5f, APRON_X0 + STALL_LENGTH,
                    z + LINE_WIDTH * 0.5f, MARKING_Y);
    }
}

}  // namespace team20