#include "Tower.h"

#include "Layout.h"

namespace team20 {

using namespace citylab;

namespace {

// Tower dimensions (tower frame, origin at the centre of the platform)
constexpr Color PLATFORM_GREY = {0.35f, 0.35f, 0.35f};
constexpr float PLATFORM_H = 0.5f;

constexpr float SHAFT_W = 6.0f;
constexpr float SHAFT_H = 13.0f;

constexpr float BAND_W = 6.5f;
constexpr float BAND_H = 0.5f;
constexpr int BAND_COUNT = 3;
constexpr float BAND_Y[BAND_COUNT] = {3.5f, 7.5f, 11.5f};

constexpr float OPENING_W = 1.2f;
constexpr float OPENING_H = 1.5f;
constexpr float OPENING_Y = 5.0f;
constexpr float OPENING_X = 1.5f;
constexpr float OPENING_DEPTH = 0.15f;

constexpr float TOP_SLAB_W = 8.0f;
constexpr float TOP_SLAB_H = 0.5f;
constexpr float PARAPET_W = 4.0f;
constexpr float PARAPET_H = 1.0f;
constexpr float CAP_W = 5.0f;
constexpr float CAP_H = 0.3f;

constexpr float SHAFT_TOP = PLATFORM_H + SHAFT_H;  // 13.5

static_assert(BAND_W <= TOWER_BASE, "bands must stay on the platform");
static_assert(TOP_SLAB_W <= TOWER_BASE, "top slab must stay over the platform");

void setColor(const Color& c) { glColor3f(c.r, c.g, c.b); }

// Leaf: box with its base at y (tower frame), centred on x, z.
void towerBox(float x, float y, float z, float w, float h, float d) {
    glPushMatrix();
    glTranslatef(x, y + h * 0.5f, z);
    glScalef(w, h, d);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

// Level 2: platform and shaft.
void drawBody() {
    setColor(PLATFORM_GREY);
    towerBox(0.0f, 0.0f, 0.0f, TOWER_BASE, PLATFORM_H, TOWER_BASE);
    setColor(WALL_RED);
    towerBox(0.0f, PLATFORM_H, 0.0f, SHAFT_W, SHAFT_H, SHAFT_W);
}

// Level 2: white bands, from the data array.
void drawBands() {
    setColor(TRIM_WHITE);
    for (int i = 0; i < BAND_COUNT; ++i) {
        towerBox(0.0f, BAND_Y[i], 0.0f, BAND_W, BAND_H, BAND_W);
    }
}

// Level 2: training openings on the front side.
void drawOpenings() {
    setColor(GLASS_DARK);
    for (int side = -1; side <= 1; side += 2) {
        towerBox(static_cast<float>(side) * OPENING_X, OPENING_Y, SHAFT_W * 0.5f + 0.05f,
                 OPENING_W, OPENING_H, OPENING_DEPTH);
    }
}

// Level 2: top slab, parapet and cap.
void drawTop() {
    setColor(PLATFORM_GREY);
    towerBox(0.0f, SHAFT_TOP, 0.0f, TOP_SLAB_W, TOP_SLAB_H, TOP_SLAB_W);
    setColor(WALL_RED);
    towerBox(0.0f, SHAFT_TOP + TOP_SLAB_H, 0.0f, PARAPET_W, PARAPET_H, PARAPET_W);
    setColor(TRIM_WHITE);
    towerBox(0.0f, SHAFT_TOP + TOP_SLAB_H + PARAPET_H, 0.0f, CAP_W, CAP_H, CAP_W);
}

}  // namespace

// Level 1: the tower; its place in the plot comes from TOWER.
void drawTower() {
    glPushMatrix();
    glTranslatef(TOWER.x, 0.0f, TOWER.z);
    glRotatef(TOWER.rotY, 0.0f, 1.0f, 0.0f);

    drawBody();
    drawBands();
    drawOpenings();
    drawTop();

    glPopMatrix();
}

}  // namespace team20
