#include "CommandBuilding.h"
#include "MotionData.h"
#include "SiteData.h"

namespace team20 {

using namespace citylab;

namespace {

void setColor(const Color& c) { glColor3f(c.r, c.g, c.b); }

// Leaf: box with unequal scale factors, standing on y = 0 of the current frame.
void solidBox(float w, float h, float d) {
    glPushMatrix();
    glTranslatef(0.0f, h * 0.5f, 0.0f);
    glScalef(w, h, d);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

// Flat rectangle from its corners (x0 < x1, z0 < z1).
void rectCorners(float x0, float z0, float x1, float z1, float y) {
    glPushMatrix();
    glTranslatef((x0 + x1) * 0.5f, y, (z0 + z1) * 0.5f);
    shapes::plane(x1 - x0, z1 - z0);
    glPopMatrix();
}

// Level 3: glass window, base on y = 0, wall surface at z = 0.
void drawGlassWindow() {
    setColor(CMD_FRAME);
    solidBox(CMD_WIN_W + 2.0f * CMD_WIN_FRAME, CMD_WIN_H + 2.0f * CMD_WIN_FRAME, CMD_WIN_DEPTH);
    setColor(CMD_GLASS);
    glPushMatrix();
    glTranslatef(0.0f, CMD_WIN_FRAME, 0.0f);
    solidBox(CMD_WIN_W, CMD_WIN_H, CMD_WIN_DEPTH + 2.0f * CMD_WIN_LIFT);
    glPopMatrix();
}

// Level 3: entrance door, base on y = 0, wall surface at z = 0.
void drawEntranceDoor() {
    setColor(CMD_FRAME);
    solidBox(CMD_DOOR_W + 2.0f * CMD_WIN_FRAME, CMD_DOOR_H + CMD_WIN_FRAME, CMD_DOOR_DEPTH);
    setColor(CMD_DOOR_DARK);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, CMD_WIN_LIFT);
    solidBox(CMD_DOOR_W, CMD_DOOR_H, CMD_DOOR_DEPTH);
    glPopMatrix();
}

// Level 2: one storey in the building frame; windows and door are children.
void drawCommandFloor(int index) {
    glPushMatrix();
    glTranslatef(0.0f, static_cast<float>(index) * CMD_FLOOR_H, 0.0f);

    setColor(CMD_WALL);
    solidBox(CMD_WIDTH, CMD_FLOOR_H, CMD_DEPTH);

    setColor(CMD_BAND);  // slab edge at the top of the storey
    glPushMatrix();
    glTranslatef(0.0f, CMD_FLOOR_H - CMD_BAND_H, 0.0f);
    solidBox(CMD_WIDTH + 2.0f * CMD_BAND_PROUD, CMD_BAND_H, CMD_DEPTH + 2.0f * CMD_BAND_PROUD);
    glPopMatrix();

    for (int col = 0; col < CMD_COLS; ++col) {
        const bool isDoorSlot = (index == 0 && col == CMD_COLS / 2);
        glPushMatrix();
        glTranslatef((static_cast<float>(col) - static_cast<float>(CMD_COLS - 1) * 0.5f) *
                         CMD_COL_PITCH,
                     isDoorSlot ? 0.0f : CMD_WIN_BASE, CMD_DEPTH * 0.5f);
        if (isDoorSlot) drawEntranceDoor(); else drawGlassWindow();
        glPopMatrix();
    }

    glPopMatrix();
}

// Level 2: red canopy over the entrance, in the building frame.
void drawCanopy() {
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, CMD_DEPTH * 0.5f + CMD_CANOPY_DEPTH * 0.5f);

    setColor(CMD_RED);
    glPushMatrix();
    glTranslatef(0.0f, CMD_CANOPY_Y, 0.0f);
    solidBox(CMD_CANOPY_W, CMD_CANOPY_THICK, CMD_CANOPY_DEPTH);
    glPopMatrix();

    setColor(CMD_FRAME);
    for (int s = -1; s <= 1; s += 2) {
        glPushMatrix();
        glTranslatef(static_cast<float>(s) * (CMD_CANOPY_W * 0.5f - CMD_POST), 0.0f,
                     CMD_CANOPY_DEPTH * 0.5f - CMD_POST);
        solidBox(CMD_POST, CMD_CANOPY_Y, CMD_POST);
        glPopMatrix();
    }
    glPopMatrix();
}

// Level 3: round pad with a yellow ring and a white H, in the roof frame.
void drawRooftopHelipad() {
    glPushMatrix();
    glTranslatef(0.0f, HELI_LIFT, 0.0f);
    setColor(HELI_YELLOW);
    shapes::disk(HELI_RADIUS, HELI_SLICES);

    glTranslatef(0.0f, HELI_LIFT, 0.0f);
    setColor(HELI_GREY);
    shapes::disk(HELI_RADIUS - HELI_RING, HELI_SLICES);

    glTranslatef(0.0f, HELI_LIFT, 0.0f);
    setColor(HELI_WHITE);
    for (int s = -1; s <= 1; s += 2) {  // the two legs of the H
        glPushMatrix();
        glTranslatef(static_cast<float>(s) * HELI_GAP * 0.5f, 0.0f, 0.0f);
        solidBox(HELI_BAR_W, HELI_MARK_H, HELI_ARM_LEN);
        glPopMatrix();
    }
    solidBox(HELI_GAP, HELI_MARK_H, HELI_BAR_W);  // crossbar
    glPopMatrix();
}

// Level 2: roof slab, parapet and the helipad, in the building frame.
void drawCommandRoof() {
    const float slabW = CMD_WIDTH + 2.0f * CMD_ROOF_OVER;
    const float slabD = CMD_DEPTH + 2.0f * CMD_ROOF_OVER;

    glPushMatrix();
    glTranslatef(0.0f, CMD_ROOF_Y, 0.0f);

    setColor(CMD_BAND);
    solidBox(slabW, CMD_SLAB, slabD);

    glTranslatef(0.0f, CMD_SLAB, 0.0f);  // roof surface frame
    for (int s = -1; s <= 1; s += 2) {
        glPushMatrix();  // front and back parapet
        glTranslatef(0.0f, 0.0f, static_cast<float>(s) * (slabD - CMD_PARAPET_T) * 0.5f);
        solidBox(slabW, CMD_PARAPET_H, CMD_PARAPET_T);
        glPopMatrix();
        glPushMatrix();  // side parapets
        glTranslatef(static_cast<float>(s) * (slabW - CMD_PARAPET_T) * 0.5f, 0.0f, 0.0f);
        solidBox(CMD_PARAPET_T, CMD_PARAPET_H, slabD - 2.0f * CMD_PARAPET_T);
        glPopMatrix();
    }

    drawRooftopHelipad();
    glPopMatrix();
}

// Sidewalk from the gate path east to the entrance (plot frame).
void drawCommandPath() {
    const float half = PATH_HALF;
    const float doorX = COMMAND.x;
    const float frontZ = COMMAND.z + CMD_DEPTH * 0.5f;

    setColor(CMD_PATH_COLOR);
    rectCorners(ENTRY_PATH_X + half, CMD_PATH_Z - half, doorX + half, CMD_PATH_Z + half, PATH_Y);
    rectCorners(doorX - half, frontZ, doorX + half, CMD_PATH_Z - half, PATH_Y);
}

}  // namespace

// Entrance door leaf in the plot frame, hinged at its left edge.
void drawCommandDoorLeaf(float angleDeg) {
    const float hingeX = -CMD_DOOR_W * 0.5f;  // p, in the building frame
    const float leafZ = CMD_DEPTH * 0.5f + COMMAND_LEAF_OFFSET;

    glEnable(GL_NORMALIZE);
    glPushMatrix();
    glTranslatef(COMMAND.x, 0.0f, COMMAND.z);
    glRotatef(COMMAND.rotY, 0.0f, 1.0f, 0.0f);

    glTranslatef(hingeX, 0.0f, leafZ);       // T(p)
    glRotatef(angleDeg, 0.0f, 1.0f, 0.0f);   // R
    glTranslatef(-hingeX, 0.0f, -leafZ);     // T(-p)

    setColor(CMD_DOOR_NAVY);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, leafZ);
    solidBox(CMD_DOOR_W, CMD_DOOR_H, COMMAND_LEAF_DEPTH);
    glPopMatrix();
    glPopMatrix();
}
// Level 1: the building; its place in the plot comes from COMMAND.
void drawCommandBuilding() {
    drawCommandPath();

    glPushMatrix();
    glTranslatef(COMMAND.x, 0.0f, COMMAND.z);
    glRotatef(COMMAND.rotY, 0.0f, 1.0f, 0.0f);

    for (int i = 0; i < CMD_FLOORS; ++i) drawCommandFloor(i);
    drawCanopy();
    drawCommandRoof();

    glPopMatrix();
}

}  // namespace team20