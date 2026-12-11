#include "Vehicles.h"
#include "Layout.h"

#include <cmath>

namespace team20 {

using namespace citylab;

namespace {

constexpr Color RED = {0.78f, 0.12f, 0.10f};
constexpr Color VEHICLE_DARK_RED = {0.48f, 0.06f, 0.05f};
constexpr Color WHITE = {0.92f, 0.93f, 0.90f};
constexpr Color BLACK = {0.08f, 0.09f, 0.10f};
constexpr Color TIRE = {0.035f, 0.04f, 0.045f};
constexpr Color GLASS = {0.20f, 0.38f, 0.48f};
constexpr Color METAL = {0.58f, 0.61f, 0.64f};
constexpr Color YELLOW = {0.98f, 0.78f, 0.12f};

// Vertex budget: low subdivision on every sphere, fewer (larger) beads on the hose coil.
constexpr int HOSE_BEADS = 14;

// Ladder hinge point p on the truck (truck frame) and the raise angle.
constexpr float LADDER_HINGE_Y = 2.35f;
constexpr float LADDER_HINGE_Z = -1.25f;
constexpr float LADDER_RAISE_DEG = 35.0f;

void setColor(const Color& c) {
    glColor3f(c.r, c.g, c.b);
}

// Draw a box whose bottom is on y = 0.
void solidBox(float w, float h, float d) {
    glPushMatrix();
    glTranslatef(0.0f, h * 0.5f, 0.0f);
    glScalef(w, h, d);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawWheel(float x, float z, float radius) {
    glPushMatrix();
    glTranslatef(x, radius, z);

    setColor(TIRE);
    glPushMatrix();
    glScalef(0.42f, 1.0f, 1.0f);
    shapes::sphere(radius, 8, 6);
    glPopMatrix();

    setColor(METAL);
    glPushMatrix();
    glTranslatef(x > 0.0f ? 0.20f : -0.20f, 0.0f, 0.0f);
    glScalef(0.18f, 0.48f, 0.48f);
    shapes::sphere(1.0f, 6, 4);
    glPopMatrix();

    glPopMatrix();
}

void drawBeacon(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    setColor(BLACK);
    solidBox(0.42f, 0.08f, 0.30f);
    glTranslatef(0.0f, 0.08f, 0.0f);
    glColor3f(0.95f, 0.12f, 0.06f);
    shapes::sphere(0.19f, 6, 4);
    glPopMatrix();
}

void drawMirror(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 1.75f, z);
    setColor(BLACK);
    solidBox(0.08f, 0.08f, 0.32f);
    glTranslatef(x > 0.0f ? 0.04f : -0.04f, 0.10f, 0.0f);
    setColor(GLASS);
    solidBox(0.12f, 0.24f, 0.25f);
    glPopMatrix();
}

// Side windows on both sides of the cabin.
void drawCabSideWindows() {
    for (int side = -1; side <= 1; side += 2) {
        for (int i = 0; i < 2; ++i) {
            const float z = 1.55f + i * 0.88f;
            glPushMatrix();
            glTranslatef(static_cast<float>(side) * 1.265f, 1.92f, z);

            setColor(BLACK);
            solidBox(0.075f, 0.76f, 0.78f);

            glTranslatef(static_cast<float>(side) * 0.045f, 0.0f, 0.0f);
            setColor(GLASS);
            solidBox(0.035f, 0.64f, 0.66f);
            glPopMatrix();
        }

        // Door handle.
        glPushMatrix();
        glTranslatef(static_cast<float>(side) * 1.285f, 1.30f, 1.15f);
        setColor(METAL);
        solidBox(0.07f, 0.07f, 0.28f);
        glPopMatrix();
    }
}

// Individual equipment doors with shutter slats and metal latches.
void drawEquipmentCompartments() {
    for (int side = -1; side <= 1; side += 2) {
        for (int i = 0; i < 3; ++i) {
            const float z = -2.05f + i * 1.12f;

            glPushMatrix();
            glTranslatef(static_cast<float>(side) * 1.305f, 1.13f, z);

            setColor(VEHICLE_DARK_RED);
            solidBox(0.10f, 0.82f, 0.98f);

            glTranslatef(static_cast<float>(side) * 0.06f, 0.0f, 0.0f);
            setColor(RED);
            solidBox(0.035f, 0.70f, 0.86f);

            setColor(WHITE);
            for (int slat = 0; slat < 4; ++slat) {
                glPushMatrix();
                glTranslatef(static_cast<float>(side) * 0.025f,
                             -0.25f + slat * 0.16f, 0.0f);
                solidBox(0.025f, 0.025f, 0.78f);
                glPopMatrix();
            }

            setColor(METAL);
            glPushMatrix();
            glTranslatef(static_cast<float>(side) * 0.05f, 0.0f, 0.34f);
            solidBox(0.035f, 0.12f, 0.07f);
            glPopMatrix();

            glPopMatrix();
        }
    }
}

// Hose reels and visible hose tails on both sides.
void drawHoseReels() {
    for (int side = -1; side <= 1; side += 2) {
        const float sx = static_cast<float>(side);

        glPushMatrix();
        glTranslatef(sx * 1.43f, 1.22f, -2.42f);

        // Reel drum.
        setColor(BLACK);
        glPushMatrix();
        glScalef(0.10f, 0.40f, 0.40f);
        shapes::sphere(1.0f, 8, 6);
        glPopMatrix();

        // Central metal hub.
        setColor(METAL);
        glPushMatrix();
        glScalef(0.13f, 0.12f, 0.12f);
        shapes::sphere(1.0f, 6, 4);
        glPopMatrix();
        glPopMatrix();

        // Coiled red hose around the reel.
        setColor(RED);
        for (int i = 0; i < HOSE_BEADS; ++i) {
            const float a = static_cast<float>(i) * 6.2831853f / HOSE_BEADS;
            glPushMatrix();
            glTranslatef(sx * 1.51f,
                         1.22f + 0.29f * std::sin(a),
                         -2.42f + 0.29f * std::cos(a));
            shapes::sphere(0.11f, 6, 4);
            glPopMatrix();
        }

        // Short hanging hose tail.
        setColor(RED);
        for (int i = 0; i < 5; ++i) {
            glPushMatrix();
            glTranslatef(sx * 1.48f, 0.92f - i * 0.10f, -2.05f + i * 0.08f);
            shapes::sphere(0.065f, 6, 4);
            glPopMatrix();
        }
    }
}

// Ladder rails, rungs and a safety basket at its tip.
void drawRaisedLadder() {
    glPushMatrix();

    // Rotation about the hinge point p = (0, LADDER_HINGE_Y, LADDER_HINGE_Z):
    //   M = T(p) * R * T(-p)
    // The calls are written left to right, but a vertex is transformed right to left:
    //   1) T(-p) moves the hinge point to the origin,
    //   2) R turns the ladder about the x axis (raises its tip),
    //   3) T(p) moves the hinge point back to where it was on the truck.
    glTranslatef(0.0f, LADDER_HINGE_Y, LADDER_HINGE_Z);      // T(p)
    glRotatef(LADDER_RAISE_DEG, 1.0f, 0.0f, 0.0f);           // R, about the hinge
    glTranslatef(0.0f, -LADDER_HINGE_Y, -LADDER_HINGE_Z);    // T(-p)

    setColor(METAL);
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(static_cast<float>(side) * 0.32f, 2.35f, -4.25f);
        solidBox(0.13f, 0.18f, 6.0f);
        glPopMatrix();
    }

    setColor(WHITE);
    for (int i = 0; i < 12; ++i) {
        glPushMatrix();
        glTranslatef(0.0f, 2.35f, -1.65f - i * 0.48f);
        solidBox(0.72f, 0.10f, 0.10f);
        glPopMatrix();
    }

    // Ladder tip connector.
    setColor(RED);
    glPushMatrix();
    glTranslatef(0.0f, 2.35f, -7.35f);
    solidBox(0.90f, 0.22f, 0.45f);
    glPopMatrix();

    // Rescue basket/platform.
    glPushMatrix();
    glTranslatef(0.0f, 2.20f, -7.78f);

    setColor(VEHICLE_DARK_RED);
    solidBox(1.05f, 0.12f, 0.82f);

    setColor(WHITE);
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(static_cast<float>(side) * 0.48f, 0.34f, 0.0f);
        solidBox(0.07f, 0.58f, 0.82f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 0.34f, static_cast<float>(side) * 0.37f);
        solidBox(0.96f, 0.58f, 0.07f);
        glPopMatrix();
    }

    setColor(RED);
    glPushMatrix();
    glTranslatef(0.0f, 0.12f, 0.0f);
    solidBox(0.82f, 0.10f, 0.58f);
    glPopMatrix();

    glPopMatrix();
    glPopMatrix();
}

void drawFireTruckAt(float x, float z, float rotY) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);

    // Chassis.
    setColor(BLACK);
    glPushMatrix();
    glTranslatef(0.0f, 0.55f, 0.0f);
    solidBox(2.65f, 0.55f, 6.8f);
    glPopMatrix();

    // Main rear body and reflective stripe.
    setColor(RED);
    glPushMatrix();
    glTranslatef(0.0f, 0.95f, -0.75f);
    solidBox(2.55f, 1.15f, 3.8f);
    glPopMatrix();

    setColor(WHITE);
    glPushMatrix();
    glTranslatef(0.0f, 1.12f, -0.75f);
    solidBox(2.59f, 0.18f, 3.82f);
    glPopMatrix();

    // Front cabin.
    setColor(RED);
    glPushMatrix();
    glTranslatef(0.0f, 1.25f, 2.05f);
    solidBox(2.50f, 1.95f, 2.15f);
    glPopMatrix();

    // Front windshield with a dark frame.
    setColor(BLACK);
    glPushMatrix();
    glTranslatef(0.0f, 2.05f, 3.145f);
    solidBox(2.10f, 0.91f, 0.07f);
    glPopMatrix();

    setColor(GLASS);
    glPushMatrix();
    glTranslatef(0.0f, 2.07f, 3.19f);
    solidBox(1.92f, 0.72f, 0.035f);
    glPopMatrix();

    drawCabSideWindows();

    // Front bumper and rubber end caps.
    setColor(METAL);
    glPushMatrix();
    glTranslatef(0.0f, 0.48f, 3.48f);
    solidBox(2.75f, 0.30f, 0.30f);
    glPopMatrix();

    setColor(BLACK);
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(static_cast<float>(side) * 1.12f, 0.48f, 3.50f);
        solidBox(0.42f, 0.32f, 0.32f);
        glPopMatrix();
    }

    // Front grille.
    setColor(BLACK);
    glPushMatrix();
    glTranslatef(0.0f, 0.92f, 3.16f);
    solidBox(0.90f, 0.42f, 0.07f);
    glPopMatrix();

    // Headlights and amber indicators.
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(static_cast<float>(side) * 0.92f, 0.88f, 3.20f);
        setColor(WHITE);
        solidBox(0.30f, 0.25f, 0.10f);
        glTranslatef(0.0f, -0.22f, 0.0f);
        setColor(YELLOW);
        solidBox(0.18f, 0.10f, 0.08f);
        glPopMatrix();
    }

    drawEquipmentCompartments();
    drawHoseReels();

    // Six wheels.
    for (int side = -1; side <= 1; side += 2) {
        drawWheel(static_cast<float>(side) * 1.35f, -2.25f, 0.62f);
        drawWheel(static_cast<float>(side) * 1.35f, 0.0f, 0.62f);
        drawWheel(static_cast<float>(side) * 1.35f, 2.35f, 0.62f);
    }

    drawMirror(-1.30f, 2.65f);
    drawMirror(1.30f, 2.65f);

    // Roof platform and ladder hinge.
    setColor(WHITE);
    glPushMatrix();
    glTranslatef(0.0f, 2.30f, -0.85f);
    solidBox(1.95f, 0.18f, 2.0f);
    glPopMatrix();

    setColor(VEHICLE_DARK_RED);
    glPushMatrix();
    glTranslatef(0.0f, 2.35f, -1.25f);
    shapes::sphere(0.35f, 8, 6);
    glPopMatrix();

    drawRaisedLadder();

    drawBeacon(-0.75f, 2.30f, 2.0f);
    drawBeacon(0.75f, 2.30f, 2.0f);

    glPopMatrix();
}

} 

// The only truck: near the gate, beside the entry sidewalk.
void drawFireTruck() {
    drawFireTruckAt(FIRE_TRUCK.x, FIRE_TRUCK.z, FIRE_TRUCK.rotY);
}


} // namespace team20
