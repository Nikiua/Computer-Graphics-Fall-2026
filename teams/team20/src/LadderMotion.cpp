#include "LadderMotion.h"

#include <cmath>

#include "Layout.h"

namespace team20 {

using namespace citylab;

namespace {

constexpr float TWO_PI = 6.2831853f;

// Hinge point p on the truck roof platform (truck frame, metres).
constexpr float LADDER_HINGE_Y_M = 2.35f;
constexpr float LADDER_HINGE_Z_M = -1.25f;

constexpr float LADDER_TURN_MAX_DEG = 40.0f;   // joint 1 swings +-40 deg (80 deg total)
constexpr float LADDER_TURN_PERIOD_S = 14.0f;

constexpr float LADDER_LIFT_MIN_DEG = 15.0f;   // joint 2, 40 deg of travel
constexpr float LADDER_LIFT_MAX_DEG = 55.0f;
constexpr float LADDER_LIFT_PERIOD_S = 10.0f;

constexpr float LADDER_EXTEND_MAX_M = 3.0f;    // joint 3, 3 m of travel
constexpr float LADDER_EXTEND_PERIOD_S = 8.0f;
constexpr float LADDER_EXTEND_PHASE = 0.25f;   // fraction of a period

// Stowed pose (ladder folded down on the roof) and the time it takes to get there.
constexpr float LADDER_STOWED_TURN_DEG = 0.0f;
constexpr float LADDER_STOWED_LIFT_DEG = 0.0f;
constexpr float LADDER_STOWED_EXTEND_M = 0.0f;
constexpr float LADDER_STOW_S = 2.0f;

// All periods divide this, so wrapping the clock never makes a joint jump.
constexpr float LADDER_CYCLE_S = 280.0f;  // 20 * 14 = 28 * 10 = 35 * 8

// ---- Geometry (each part modelled relative to its own joint, pointing towards -z) ----
constexpr float LOWER_LENGTH_M = 6.0f;
constexpr int LOWER_RUNGS = 12;
constexpr float RUNG_FIRST_M = 0.4f;
constexpr float RUNG_PITCH_M = 0.48f;
constexpr float EXT_LENGTH_M = 4.0f;
constexpr float EXT_RETRACTED_OFFSET_M = 2.0f;  // rear end of the extension at s = 0
constexpr int EXT_RUNGS = 8;
constexpr float EXT_LIFT_M = 0.12f;             // rides just above the lower rungs

constexpr Color LADDER_METAL = {0.58f, 0.61f, 0.64f};
constexpr Color LADDER_WHITE = {0.92f, 0.93f, 0.90f};
constexpr Color LADDER_RED = {0.78f, 0.12f, 0.10f};
constexpr Color LADDER_DARK_RED = {0.48f, 0.06f, 0.05f};

void setColor(const Color& c) { glColor3f(c.r, c.g, c.b); }

// Box standing on y = 0 of the current frame.
void solidBox(float w, float h, float d) {
    glPushMatrix();
    glTranslatef(0.0f, h * 0.5f, 0.0f);
    glScalef(w, h, d);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

// Smooth periodic value between lo and hi: zero speed at both ends, no jump when it repeats.
float swing(float lo, float hi, float periodS, float phase, float clockS) {
    return lo + (hi - lo) * 0.5f * (1.0f - std::cos(TWO_PI * (clockS / periodS + phase)));
}

void compileList(GLuint list, void (*body)()) {
    glNewList(list, GL_COMPILE);
    body();
    glEndList();
}

// Level 1 geometry: round-ish turntable plate under the ladder.
void turntableGeometry() {
    setColor(LADDER_METAL);
    glPushMatrix();
    glTranslatef(0.0f, -0.12f, 0.0f);
    solidBox(0.9f, 0.12f, 0.9f);
    glPopMatrix();
}

// Level 2 geometry: rails and rungs from the hinge (z = 0) to z = -LOWER_LENGTH_M.
void lowerGeometry() {
    setColor(LADDER_METAL);
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(static_cast<float>(side) * 0.32f, 0.0f, -LOWER_LENGTH_M * 0.5f);
        solidBox(0.13f, 0.18f, LOWER_LENGTH_M);
        glPopMatrix();
    }
    setColor(LADDER_WHITE);
    for (int i = 0; i < LOWER_RUNGS; ++i) {
        glPushMatrix();
        glTranslatef(0.0f, 0.04f, -(RUNG_FIRST_M + static_cast<float>(i) * RUNG_PITCH_M));
        solidBox(0.72f, 0.10f, 0.10f);
        glPopMatrix();
    }
    // Guide sleeve at the tip that the extension slides through
    setColor(LADDER_RED);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -LOWER_LENGTH_M);
    solidBox(0.90f, 0.22f, 0.45f);
    glPopMatrix();
}

// Level 3 geometry: narrower rails and rungs from its rear end (z = 0) to z = -EXT_LENGTH_M.
void extensionGeometry() {
    setColor(LADDER_METAL);
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(static_cast<float>(side) * 0.20f, EXT_LIFT_M, -EXT_LENGTH_M * 0.5f);
        solidBox(0.10f, 0.14f, EXT_LENGTH_M);
        glPopMatrix();
    }
    setColor(LADDER_WHITE);
    for (int i = 0; i < EXT_RUNGS; ++i) {
        glPushMatrix();
        glTranslatef(0.0f, EXT_LIFT_M + 0.02f, -(0.3f + static_cast<float>(i) * RUNG_PITCH_M));
        solidBox(0.50f, 0.08f, 0.08f);
        glPopMatrix();
    }
}

// Rescue basket, hanging from the pivot at the extension tip (frame origin = pivot).
void basketGeometry() {
    // Connector arm
    setColor(LADDER_RED);
    glPushMatrix();
    glTranslatef(0.0f, EXT_LIFT_M - 0.04f, -0.22f);
    solidBox(0.50f, 0.18f, 0.45f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, -0.20f, -0.90f);
    setColor(LADDER_DARK_RED);
    solidBox(1.05f, 0.12f, 0.82f);
    setColor(LADDER_WHITE);
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(static_cast<float>(side) * 0.48f, 0.12f, 0.0f);
        solidBox(0.07f, 0.58f, 0.82f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(0.0f, 0.12f, static_cast<float>(side) * 0.37f);
        solidBox(0.96f, 0.58f, 0.07f);
        glPopMatrix();
    }
    setColor(LADDER_RED);
    glPushMatrix();
    glTranslatef(0.0f, 0.12f, 0.0f);
    solidBox(0.82f, 0.05f, 0.58f);
    glPopMatrix();
    glPopMatrix();
}

}  // namespace

LadderMotion::LadderMotion() { reset(); }

void LadderMotion::applyPose() {
    const float turnFree = LADDER_TURN_MAX_DEG * std::sin(TWO_PI * clockS_ / LADDER_TURN_PERIOD_S);
    const float liftFree =
        swing(LADDER_LIFT_MIN_DEG, LADDER_LIFT_MAX_DEG, LADDER_LIFT_PERIOD_S, 0.0f, clockS_);
    const float extendFree =
        swing(0.0f, LADDER_EXTEND_MAX_M, LADDER_EXTEND_PERIOD_S, LADDER_EXTEND_PHASE, clockS_);

    // smoothstep(b) = b^2 (3 - 2b): slow start and slow end, so folding and releasing never jerk.
    const float b = stowBlend_;
    const float w = b * b * (3.0f - 2.0f * b);
    turnDeg_ = turnFree + (LADDER_STOWED_TURN_DEG - turnFree) * w;
    liftDeg_ = liftFree + (LADDER_STOWED_LIFT_DEG - liftFree) * w;
    extendM_ = extendFree + (LADDER_STOWED_EXTEND_M - extendFree) * w;
}

void LadderMotion::update(const Frame& frame) {
    const float dt = static_cast<float>(frame.dt);
    clockS_ = std::fmod(clockS_ + dt, LADDER_CYCLE_S);
    const float step = dt / LADDER_STOW_S;
    stowBlend_ = stowTarget_ ? std::fmin(1.0f, stowBlend_ + step) : std::fmax(0.0f, stowBlend_ - step);
    applyPose();
}

void LadderMotion::reset() {
    clockS_ = 0.0f;
    stowTarget_ = false;
    stowBlend_ = 0.0f;
    applyPose();
}

void LadderMotion::buildLists() const {
    const GLuint first = glGenLists(4);
    turntableList_ = first;
    lowerList_ = first + 1;
    extensionList_ = first + 2;
    basketList_ = first + 3;
    compileList(turntableList_, turntableGeometry);
    compileList(lowerList_, lowerGeometry);
    compileList(extensionList_, extensionGeometry);
    compileList(basketList_, basketGeometry);
    built_ = true;
}

void LadderMotion::draw() const {
    if (!built_) buildLists();
    glEnable(GL_NORMALIZE);  // the boxes are scaled unevenly

    // Every joint frame has its origin ON its pivot, so a rotation there turns the part about
    // its own hinge. Each child inherits the motion of all its parents:
    //   M_basket = T(hinge) Ry(turn) Rx(lift) T(0,0,-(offset+s)) T(0,0,-len) Rx(-lift)
    glPushMatrix();

    // Level 1: turntable. Origin = hinge point p, rotating about the vertical axis.
    glTranslatef(0.0f, LADDER_HINGE_Y_M, LADDER_HINGE_Z_M);
    glRotatef(turnDeg_, 0.0f, 1.0f, 0.0f);
    glCallList(turntableList_);

    // Level 2: lower ladder, lifted about the horizontal hinge (the same origin).
    glRotatef(liftDeg_, 1.0f, 0.0f, 0.0f);
    glCallList(lowerList_);

    // Level 3: extension, slides out along the ladder (-z of the level-2 frame).
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -(EXT_RETRACTED_OFFSET_M + extendM_));
    glCallList(extensionList_);

    // Basket: pivot at the extension tip, counter-rotated so it stays level while the ladder lifts.
    glTranslatef(0.0f, 0.0f, -EXT_LENGTH_M);
    glRotatef(-liftDeg_, 1.0f, 0.0f, 0.0f);
    glCallList(basketList_);
    glPopMatrix();

    glPopMatrix();
}

}  // namespace team20
