#include "Station.h"

#include "Layout.h"

namespace team20 {

using namespace citylab;

namespace {

// Lantern dimensions (lantern frame, origin on the wall)
constexpr float LANTERN_ARM = 0.3f;
constexpr float LANTERN_PLATE = 0.34f;
constexpr float LANTERN_PLATE_H = 0.06f;
constexpr float LANTERN_GLASS_W = 0.28f;
constexpr float LANTERN_GLASS_H = 0.5f;
constexpr float LANTERN_POST = 0.04f;
constexpr float LANTERN_CAP_RADIUS = 0.25f;
constexpr float LANTERN_CAP_H = 0.28f;
constexpr float LANTERN_KNOB = 0.05f;

void setColor(const Color& c) { glColor3f(c.r, c.g, c.b); }

// Leaf: box with unequal scale factors, standing on y = 0 of the current frame.
void solidBox(float w, float h, float d) {
    glPushMatrix();
    glTranslatef(0.0f, h * 0.5f, 0.0f);
    glScalef(w, h, d);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

// Leaf: one flame layer as a triangle fan, facing +z in the emblem frame.
void drawFlameLayer(const FlameLayer& layer, float z) {
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, z);
    glScalef(FLAME_SCALE, FLAME_SCALE, 1.0f);
    glTranslatef(0.0f, FLAME_ANCHOR_Y, 0.0f);  // shrink about the base
    glScalef(layer.scale, layer.scale, 1.0f);
    glTranslatef(0.0f, -FLAME_ANCHOR_Y, 0.0f);

    setColor(layer.color);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(FLAME_CENTER.x, FLAME_CENTER.y, 0.0f);
    for (int i = 0; i < FLAME_POINTS; ++i) {
        glVertex3f(FLAME_OUTLINE[i].x, FLAME_OUTLINE[i].y, 0.0f);
    }
    glVertex3f(FLAME_OUTLINE[0].x, FLAME_OUTLINE[0].y, 0.0f);  // close the fan
    glEnd();
    glPopMatrix();
}



// Level 3: round white emblem with a three-layer flame and sparkles.
void drawEmblem() {
    glPushMatrix();
    glTranslatef(0.0f, EMBLEM_Y, PEDIMENT_DEPTH * 0.5f + EMBLEM_LIFT);

    setColor(TRIM_WHITE);
    glPushMatrix();
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);  // disk faces +y, turn it towards +z
    shapes::disk(EMBLEM_RADIUS, 20);
    glPopMatrix();

    for (int i = 0; i < FLAME_LAYER_COUNT; ++i) {
        drawFlameLayer(FLAME_LAYERS[i], LAYER_LIFT * static_cast<float>(i + 1));
    }

    glPopMatrix();
}

// Level 3: cross-bar window, base on y = 0, wall surface at z = 0.
void drawWindow() {
    // Sill
    setColor(TRIM_WHITE);
    solidBox(WINDOW_OUTER_W + WINDOW_SILL_EXTRA_W, WINDOW_SILL_H,
             WINDOW_DEPTH + WINDOW_SILL_PROUD);

    // White frame; the cross bars are the frame showing between the panes
    glPushMatrix();
    glTranslatef(0.0f, WINDOW_SILL_H, 0.0f);
    solidBox(WINDOW_OUTER_W, WINDOW_OUTER_H, WINDOW_DEPTH);

    // Four dark panes
    setColor(GLASS_DARK);
    for (int col = -1; col <= 1; col += 2) {
        for (int row = 0; row < 2; ++row) {
            glPushMatrix();
            glTranslatef(static_cast<float>(col) * (WINDOW_MULLION + PANE_W) * 0.5f,
                         WINDOW_BORDER + static_cast<float>(row) * (PANE_H + WINDOW_MULLION),
                         0.0f);
            solidBox(PANE_W, PANE_H, WINDOW_DEPTH + 2.0f * WINDOW_PANE_LIFT);
            glPopMatrix();
        }
    }
    glPopMatrix();

    // Lintel above the frame
    setColor(DARK_RED);
    glPushMatrix();
    glTranslatef(0.0f, WINDOW_SILL_H + WINDOW_OUTER_H, 0.0f);
    solidBox(WINDOW_OUTER_W + WINDOW_LINTEL_EXTRA_W, WINDOW_LINTEL_H,
             WINDOW_DEPTH + WINDOW_LINTEL_PROUD);
    glPopMatrix();
}

// Level 3: wall lantern; origin on the wall at the height of its base plate.
void drawLantern() {
    const float post = LANTERN_GLASS_W * 0.5f - LANTERN_POST * 0.5f;

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, LANTERN_ARM);  // lantern body frame

    // Bracket arm back to the wall
    setColor(LANTERN_BLACK);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -LANTERN_ARM * 0.5f);
    solidBox(0.08f, 0.08f, LANTERN_ARM);
    glPopMatrix();

    // Base plate
    solidBox(LANTERN_PLATE, LANTERN_PLATE_H, LANTERN_PLATE);

    // Glass and four corner posts
    glPushMatrix();
    glTranslatef(0.0f, LANTERN_PLATE_H, 0.0f);
    setColor(LANTERN_GLASS);
    solidBox(LANTERN_GLASS_W, LANTERN_GLASS_H, LANTERN_GLASS_W);
    setColor(LANTERN_BLACK);
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            glPushMatrix();
            glTranslatef(static_cast<float>(sx) * post, 0.0f, static_cast<float>(sz) * post);
            solidBox(LANTERN_POST, LANTERN_GLASS_H, LANTERN_POST);
            glPopMatrix();
        }
    }

    // Pyramid cap (four slices turned square to the wall) and knob
    glTranslatef(0.0f, LANTERN_GLASS_H, 0.0f);
    glPushMatrix();
    glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
    shapes::cone(LANTERN_CAP_RADIUS, LANTERN_CAP_H, 4);
    glPopMatrix();
    glTranslatef(0.0f, LANTERN_CAP_H, 0.0f);
    shapes::sphere(LANTERN_KNOB, 6, 4);
    glPopMatrix();

    glPopMatrix();
}

// Level 3: roller door of one bay (bay frame, origin on the front wall).
void drawBayDoor() {
    setColor(DARK_RED);
    solidBox(BAY_WIDTH + 2.0f * BAY_FRAME, BAY_HEIGHT + BAY_FRAME, 0.3f);

    setColor(DOOR_GREY);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.16f);
    solidBox(BAY_WIDTH, BAY_HEIGHT, 0.1f);
    glPopMatrix();

    setColor(SLAT_GREY);
    for (int i = 1; i <= SLAT_COUNT; ++i) {
        glPushMatrix();
        glTranslatef(0.0f, BAY_HEIGHT * static_cast<float>(i) / (SLAT_COUNT + 1), 0.23f);
        solidBox(BAY_WIDTH, SLAT_THICKNESS, 0.05f);
        glPopMatrix();
    }
}

// Level 3: glass office door, opened around its side hinge (floor frame).
void drawOfficeDoor() {
    const float wallZ = STATION_DEPTH * 0.5f;
    const float leafZ = wallZ + OFFICE_LEAF_OFFSET;
    const float hingeX = OFFICE_DOOR_X - OFFICE_DOOR_W * 0.5f;  // p, in floor frame

    // Frame and dark opening behind the leaf
    setColor(DARK_RED);
    glPushMatrix();
    glTranslatef(OFFICE_DOOR_X, 0.0f, wallZ + 0.02f);
    solidBox(OFFICE_DOOR_W + OFFICE_FRAME_PAD, OFFICE_DOOR_H + OFFICE_FRAME_PAD, 0.1f);
    glPopMatrix();
    setColor(GLASS_DARK);
    glPushMatrix();
    glTranslatef(OFFICE_DOOR_X, 0.0f, wallZ + 0.09f);
    solidBox(OFFICE_DOOR_W, OFFICE_DOOR_H, 0.04f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(hingeX, 0.0f, leafZ);               // T(p)
    glRotatef(OFFICE_DOOR_ANGLE, 0.0f, 1.0f, 0.0f);  // R
    glTranslatef(-hingeX, 0.0f, -leafZ);             // T(-p)
    setColor(GLASS_BLUE);
    glPushMatrix();
    glTranslatef(OFFICE_DOOR_X, 0.0f, leafZ);
    solidBox(OFFICE_DOOR_W, OFFICE_DOOR_H, 0.08f);
    glPopMatrix();
    glPopMatrix();
}

// Level 2: one storey in the building frame; its openings are children.
void drawFloor(const FloorSpec& floor, bool isUpper) {
    glPushMatrix();
    glTranslatef(0.0f, floor.baseY, 0.0f);

    setColor(WALL_RED);
    solidBox(STATION_WIDTH, floor.height, STATION_DEPTH);

    if (isUpper) {
        const float middle = static_cast<float>(WINDOW_COUNT - 1) * 0.5f;
        for (int i = 0; i < WINDOW_COUNT; ++i) {
            glPushMatrix();
            glTranslatef((static_cast<float>(i) - middle) * WINDOW_PITCH, WINDOW_BASE,
                         STATION_DEPTH * 0.5f);
            drawWindow();
            glPopMatrix();
        }
    } else {
        drawOfficeDoor();
    }

    glPopMatrix();
}

// Level 2: one engine bay in the building frame.
void drawBay(int index) {
    glPushMatrix();
    glTranslatef(BAY_X[index], 0.0f, STATION_DEPTH * 0.5f);
    drawBayDoor();
    glPopMatrix();
}

// Level 2: wall lanterns from the data array, in the building frame.
void drawLanterns() {
    for (int i = 0; i < LANTERN_COUNT; ++i) {
        glPushMatrix();
        glTranslatef(LANTERNS[i].x, LANTERNS[i].y, STATION_DEPTH * 0.5f);
        drawLantern();
        glPopMatrix();
    }
}

// Level 2: grey corner stones on both front corners, staggered wide/narrow.
void drawQuoins() {
    setColor(QUOIN_GREY);
    for (int side = -1; side <= 1; side += 2) {
        for (int row = 0; row < QUOIN_ROWS; ++row) {
            const bool wide = ((row + (side > 0 ? 1 : 0)) % 2) == 0;
            const float w = wide ? QUOIN_WIDE : QUOIN_NARROW;
            glPushMatrix();
            glTranslatef(static_cast<float>(side) * (STATION_WIDTH - w) * 0.5f,
                         static_cast<float>(row) * QUOIN_PITCH, STATION_DEPTH * 0.5f);
            solidBox(w, QUOIN_PITCH - QUOIN_GAP, 2.0f * QUOIN_PROUD);
            glPopMatrix();
        }
    }
}

// Level 2: white band between the storeys.
void drawSignBand() {
    setColor(TRIM_WHITE);
    glPushMatrix();
    glTranslatef(0.0f, GROUND_HEIGHT, 0.0f);
    solidBox(STATION_WIDTH + 2.0f * BAND_PROUD, BAND_HEIGHT, STATION_DEPTH + 2.0f * BAND_PROUD);
    glPopMatrix();
}

// Level 2: flat roof slab.
void drawRoof() {
    setColor(DARK_RED);
    glPushMatrix();
    glTranslatef(0.0f, ROOF_Y, 0.0f);
    solidBox(STATION_WIDTH + ROOF_OVERHANG, ROOF_THICKNESS, STATION_DEPTH + ROOF_OVERHANG);
    glPopMatrix();
}

// Level 2: front pediment on the roof, flush with the slab edge.
void drawPediment() {
    const float frontZ = (STATION_DEPTH + ROOF_OVERHANG) * 0.5f;

    glPushMatrix();
    glTranslatef(0.0f, ROOF_Y + ROOF_THICKNESS, frontZ - PEDIMENT_DEPTH * 0.5f);
    setColor(WALL_RED);
    shapes::gableRoof(PEDIMENT_WIDTH, PEDIMENT_HEIGHT, PEDIMENT_DEPTH);
    drawEmblem();
    glPopMatrix();
}

}  // namespace

// Level 1: the building; its place in the plot comes from STATION.
void drawStation() {
    glEnable(GL_NORMALIZE);  // keeps lighting correct under non-uniform scale

    glPushMatrix();
    glTranslatef(STATION.x, 0.0f, STATION.z);
    glRotatef(STATION.rotY, 0.0f, 1.0f, 0.0f);

    drawFloor(GROUND_FLOOR, false);
    drawFloor(UPPER_FLOOR, true);
    for (int i = 0; i < BAY_COUNT; ++i) drawBay(i);
    drawQuoins();
    drawLanterns();
    drawSignBand();
    drawRoof();
    drawPediment();

    glPopMatrix();
}

}  // namespace team20