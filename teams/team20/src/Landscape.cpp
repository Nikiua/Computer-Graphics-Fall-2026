#include "Landscape.h"

#include "LandscapeData.h"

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

// Leaf: wheel with its axis along z, centred on its own origin.
void drawWheel() {
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -CAR_WHEEL_W * 0.5f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);  // cylinder axis from y to z
    shapes::cylinder(CAR_WHEEL_R, CAR_WHEEL_W, 10);
    glPopMatrix();
}

// Car in its own frame: long axis along x, resting on y = 0.
void drawCar(const Color& body) {
    setColor(body);
    glPushMatrix();
    glTranslatef(0.0f, CAR_CLEARANCE, 0.0f);
    solidBox(CAR_LENGTH, CAR_BODY_H, CAR_WIDTH);
    setColor(CAR_GLASS);
    glTranslatef(CAR_CABIN_SHIFT, CAR_BODY_H, 0.0f);
    solidBox(CAR_CABIN_LENGTH, CAR_CABIN_H, CAR_WIDTH * 0.9f);
    glPopMatrix();

    setColor(CAR_TYRE);
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            glPushMatrix();
            glTranslatef(static_cast<float>(sx) * CAR_WHEEL_X, CAR_WHEEL_R,
                         static_cast<float>(sz) * CAR_WIDTH * 0.5f);
            drawWheel();
            glPopMatrix();
        }
    }
}

// Planter in its own frame: stone border, soil and a row of bushes.
// Planter in its own frame: low stone border, soil and a row of bushes.
void drawPlanter(const PlanterSpec& p) {
    setColor(PLANTER_STONE);
    solidBox(p.w, PLANTER_H, p.d);

    setColor(SOIL);
    glPushMatrix();
    glTranslatef(0.0f, PLANTER_H, 0.0f);
    solidBox(p.w - 2.0f * PLANTER_WALL, PLANTER_SOIL_H, p.d - 2.0f * PLANTER_WALL);
    glPopMatrix();

    int bushes = static_cast<int>(p.w / BUSH_SPACING);
    if (bushes < 1) bushes = 1;
    for (int i = 0; i < bushes; ++i) {
        const float x = (static_cast<float>(i) - static_cast<float>(bushes - 1) * 0.5f) *
                        BUSH_SPACING;
        glPushMatrix();
        glTranslatef(x, PLANTER_H + BUSH_R * 0.5f, 0.0f);
        setColor((i % 2 == 0) ? BUSH_GREEN : BUSH_LIGHT);
        glScalef(1.0f, BUSH_SQUASH, 1.0f);
        shapes::sphere(BUSH_R, 8, 6);
        glPopMatrix();
    }
}

// Asphalt, white stall lines and the parked cars.
void drawStaffLot() {
    setColor(LOT_ASPHALT);
    rectCorners(STAFF_LOT_X0, STAFF_LOT_Z0, STAFF_LOT_X1, STAFF_LOT_Z1, ASPHALT_Y);

    setColor(LOT_LINE);
    for (int i = 0; i < STAFF_LINE_COUNT; ++i) {
        const float z = STAFF_LOT_Z0 + STAFF_FIRST_LINE + static_cast<float>(i) * STAFF_SLOT_PITCH;
        rectCorners(STAFF_LOT_X0, z - LINE_WIDTH * 0.5f, STAFF_LOT_X0 + STAFF_STALL_DEPTH,
                    z + LINE_WIDTH * 0.5f, MARKING_Y);
        rectCorners(STAFF_LOT_X1 - STAFF_STALL_DEPTH, z - LINE_WIDTH * 0.5f, STAFF_LOT_X1,
                    z + LINE_WIDTH * 0.5f, MARKING_Y);
    }

    for (int i = 0; i < CAR_COUNT; ++i) {
        const CarSpec& car = CARS[i];
        const float x = (car.side < 0) ? STAFF_LOT_X0 + STAFF_STALL_DEPTH * 0.5f
                                       : STAFF_LOT_X1 - STAFF_STALL_DEPTH * 0.5f;
        const float z = STAFF_LOT_Z0 + STAFF_FIRST_LINE +
                        (static_cast<float>(car.slot) + 0.5f) * STAFF_SLOT_PITCH;
        glPushMatrix();
        glTranslatef(x, ASPHALT_Y, z);
        drawCar(car.color);
        glPopMatrix();
    }
}

}  // namespace

void drawLandscape() {
    drawStaffLot();
    for (int i = 0; i < PLANTER_COUNT; ++i) {
        glPushMatrix();
        glTranslatef(PLANTERS[i].x, 0.0f, PLANTERS[i].z);
        glRotatef(PLANTERS[i].rotY, 0.0f, 1.0f, 0.0f);
        drawPlanter(PLANTERS[i]);
        glPopMatrix();
    }
}

}  // namespace team20