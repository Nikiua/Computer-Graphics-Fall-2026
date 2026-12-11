#pragma once

namespace team20 {

// Position and heading of one structure (plot-local metres, degrees).
struct Placement {
    float x;
    float z;
    float rotY;
};

struct Color {
    float r;
    float g;
    float b;
};

struct Vec2 {
    float x;
    float y;
};

// Main structures
constexpr Placement STATION = {0.0f, -20.0f, 0.0f};
// East side: tower and training yard face each other across the branch sidewalk.
constexpr Placement TOWER = {26.0f, -20.0f, 0.0f};
constexpr Placement TRAINING_YARD = {26.0f, -3.0f, 0.0f};
// West side: office building, in the same row as the station.
constexpr Placement OFFICE = {-26.0f, -20.0f, 0.0f};

// Ground layer heights (avoid z-fighting)
constexpr float GRASS_Y = 0.01f;
constexpr float ASPHALT_Y = 0.02f;
constexpr float PATH_Y = 0.03f;
constexpr float MARKING_Y = 0.04f;

// Station building size
constexpr float STATION_WIDTH = 30.0f;
constexpr float STATION_DEPTH = 14.0f;

// Asphalt apron from the station front to the gate
constexpr float APRON_X0 = -13.0f;
constexpr float APRON_X1 = 5.0f;
constexpr float APRON_BACK_Z = STATION.z + STATION_DEPTH * 0.5f;

// Sidewalks
constexpr float PATH_WIDTH = 2.0f;
constexpr float PATH_HALF = PATH_WIDTH * 0.5f;
constexpr float ENTRY_PATH_X = APRON_X1 + PATH_HALF;  // beside the apron
constexpr float BRANCH_Z = -10.0f;                    // east-west branch
constexpr float OFFICE_DOOR_X = 9.0f;                 // station-local x
constexpr float STUB_LENGTH = 6.0f;

// Road markings
constexpr float LINE_WIDTH = 0.2f;
constexpr float DASH_LENGTH = 2.0f;
constexpr float DASH_PERIOD = 4.0f;
constexpr float MARKING_MARGIN = 8.0f;
constexpr float CENTER_LINE_X = (APRON_X0 + APRON_X1) * 0.5f;
constexpr float STALL_LENGTH = 7.5f;
constexpr float STALL_PITCH = 5.0f;
constexpr int STALL_COUNT = 7;

// The one fire truck: parked in the stall nearest the gate (the last stall between two yellow
// lines), centred on it, with its length along x (rotY 90 turns the nose towards +x).
constexpr Placement FIRE_TRUCK = {
    APRON_X0 + STALL_LENGTH * 0.5f,
    APRON_BACK_Z + MARKING_MARGIN + 0.5f * STALL_PITCH,
    90.0f
};

// Station palette
constexpr Color WALL_RED = {0.78f, 0.24f, 0.19f};
constexpr Color DARK_RED = {0.55f, 0.14f, 0.11f};
constexpr Color TRIM_WHITE = {0.94f, 0.94f, 0.92f};
constexpr Color GLASS_DARK = {0.12f, 0.13f, 0.15f};
constexpr Color GLASS_BLUE = {0.60f, 0.80f, 0.92f};
constexpr Color DOOR_GREY = {0.88f, 0.89f, 0.90f};
constexpr Color SLAT_GREY = {0.55f, 0.57f, 0.60f};
constexpr Color QUOIN_GREY = {0.62f, 0.63f, 0.66f};
constexpr Color FLAME_YELLOW = {0.98f, 0.80f, 0.25f};

// Station storeys (station-local metres)
constexpr float GROUND_HEIGHT = 5.0f;
constexpr float UPPER_HEIGHT = 4.0f;
constexpr float ROOF_Y = GROUND_HEIGHT + UPPER_HEIGHT;
constexpr float ROOF_THICKNESS = 0.4f;
constexpr float ROOF_OVERHANG = 1.0f;

struct FloorSpec {
    float baseY;
    float height;
};
constexpr FloorSpec GROUND_FLOOR = {0.0f, GROUND_HEIGHT};
constexpr FloorSpec UPPER_FLOOR = {GROUND_HEIGHT, UPPER_HEIGHT};

// White band between the storeys
constexpr float BAND_HEIGHT = 1.4f;
constexpr float BAND_PROUD = 0.3f;

// Engine bays (roller doors)
constexpr int BAY_COUNT = 3;
constexpr float BAY_X[BAY_COUNT] = {-10.0f, -4.0f, 2.0f};
constexpr float BAY_WIDTH = 4.5f;
constexpr float BAY_HEIGHT = 4.5f;
constexpr float BAY_FRAME = 0.25f;
constexpr int SLAT_COUNT = 6;
constexpr float SLAT_THICKNESS = 0.06f;

// Office door
constexpr float OFFICE_DOOR_W = 2.0f;
constexpr float OFFICE_DOOR_H = 2.5f;
constexpr float OFFICE_DOOR_ANGLE = -60.0f;  // negative opens towards +z
constexpr float OFFICE_FRAME_PAD = 0.2f;
constexpr float OFFICE_LEAF_OFFSET = 0.15f;  // leaf distance in front of the wall

// Windows on the upper storey: white frame, cross bars, sill, lintel
constexpr int WINDOW_COUNT = 7;
constexpr float WINDOW_PITCH = 3.6f;
constexpr float WINDOW_OUTER_W = 1.6f;
constexpr float WINDOW_OUTER_H = 1.7f;
constexpr float WINDOW_BORDER = 0.12f;
constexpr float WINDOW_MULLION = 0.10f;
constexpr float WINDOW_DEPTH = 0.2f;
constexpr float WINDOW_PANE_LIFT = 0.04f;
constexpr float WINDOW_SILL_H = 0.12f;
constexpr float WINDOW_SILL_EXTRA_W = 0.3f;
constexpr float WINDOW_SILL_PROUD = 0.12f;
constexpr float WINDOW_LINTEL_H = 0.3f;
constexpr float WINDOW_LINTEL_EXTRA_W = 0.3f;
constexpr float WINDOW_LINTEL_PROUD = 0.1f;
constexpr float WINDOW_BASE = BAND_HEIGHT + 0.25f;  // above the upper floor base
constexpr float PANE_W = (WINDOW_OUTER_W - 2.0f * WINDOW_BORDER - WINDOW_MULLION) * 0.5f;
constexpr float PANE_H = (WINDOW_OUTER_H - 2.0f * WINDOW_BORDER - WINDOW_MULLION) * 0.5f;

// Grey corner stones (quoins), alternating wide and narrow
constexpr int QUOIN_ROWS = 10;
constexpr float QUOIN_PITCH = ROOF_Y / QUOIN_ROWS;
constexpr float QUOIN_GAP = 0.08f;
constexpr float QUOIN_WIDE = 1.1f;
constexpr float QUOIN_NARROW = 0.7f;
constexpr float QUOIN_PROUD = 0.12f;

// Wall lanterns (station-local x and centre height on the front wall)
struct LanternSpec {
    float x;
    float y;
};
constexpr int LANTERN_COUNT = 4;
constexpr LanternSpec LANTERNS[LANTERN_COUNT] = {
    {-13.4f, 3.4f}, {-7.0f, 3.4f}, {6.3f, 3.4f}, {11.6f, 3.4f}};
constexpr Color LANTERN_BLACK = {0.10f, 0.10f, 0.11f};
constexpr Color LANTERN_GLASS = {1.00f, 0.80f, 0.20f};

// Front pediment and flame emblem
constexpr float PEDIMENT_WIDTH = 14.0f;
constexpr float PEDIMENT_HEIGHT = 3.5f;
constexpr float PEDIMENT_DEPTH = 0.8f;
constexpr float EMBLEM_RADIUS = 1.2f;
constexpr float EMBLEM_Y = 1.6f;  // above the pediment base
constexpr float EMBLEM_LIFT = 0.03f;

// Flame outline, counter-clockwise from the bottom; star-shaped around the centre
constexpr int FLAME_POINTS = 13;
constexpr Vec2 FLAME_OUTLINE[FLAME_POINTS] = {
    {0.00f, -1.00f}, {0.40f, -0.90f}, {0.62f, -0.55f}, {0.62f, -0.10f},
    {0.50f, 0.25f},  {0.55f, 0.62f},  {0.22f, 0.30f},  {0.06f, 1.00f},
    {-0.18f, 0.45f}, {-0.50f, 0.55f}, {-0.52f, 0.10f}, {-0.64f, -0.30f},
    {-0.45f, -0.85f}};
constexpr Vec2 FLAME_CENTER = {0.0f, -0.2f};
constexpr float FLAME_SCALE = 0.85f;
constexpr float FLAME_ANCHOR_Y = -0.9f;  // inner layers shrink towards the base
constexpr float LAYER_LIFT = 0.04f;      // gap between stacked layers

struct FlameLayer {
    Color color;
    float scale;
};
constexpr int FLAME_LAYER_COUNT = 3;
constexpr FlameLayer FLAME_LAYERS[FLAME_LAYER_COUNT] = {
    {{0.88f, 0.22f, 0.10f}, 1.00f},  // outer: red-orange
    {{0.98f, 0.58f, 0.12f}, 0.75f},  // middle: orange
    {{1.00f, 0.88f, 0.30f}, 0.50f},  // core: yellow
};

// ---- Footprints of the partner's structures (used by Ground, Tower, Props) ----
constexpr float TOWER_BASE = 9.0f;   // square platform
constexpr float YARD_WIDTH = 15.0f;
constexpr float YARD_DEPTH = 12.0f;
constexpr float TOWER_FRONT_Z = TOWER.z + TOWER_BASE * 0.5f;       // sidewalk stub ends here
constexpr float YARD_BACK_Z = TRAINING_YARD.z - YARD_DEPTH * 0.5f;  // faces the branch sidewalk

// Office building (origin at the centre of its footprint, front towards +z)
constexpr float OFFICE_W = 14.0f;
constexpr float OFFICE_D = 9.0f;
constexpr float OFFICE_FRONT_Z = OFFICE.z + OFFICE_D * 0.5f;

// ---- Plot limits the layout is designed for (half extents, metres) ----
constexpr float PLOT_HALF_X = 40.0f;
constexpr float PLOT_HALF_Z = 50.0f;

// Compile-time check: a rectangle of half sizes (hw, hd) around (cx, cz) lies inside the plot.
constexpr bool fitsInPlot(float cx, float cz, float hw, float hd) {
    return cx - hw >= -PLOT_HALF_X && cx + hw <= PLOT_HALF_X &&
           cz - hd >= -PLOT_HALF_Z && cz + hd <= PLOT_HALF_Z;
}
static_assert(fitsInPlot(STATION.x, STATION.z, STATION_WIDTH * 0.5f, STATION_DEPTH * 0.5f),
              "station outside plot");
static_assert(fitsInPlot(TOWER.x, TOWER.z, TOWER_BASE * 0.5f, TOWER_BASE * 0.5f),
              "tower outside plot");
static_assert(fitsInPlot(TRAINING_YARD.x, TRAINING_YARD.z, YARD_WIDTH * 0.5f, YARD_DEPTH * 0.5f),
              "training yard outside plot");
// Truck lies along x (rotY 90): half length 8 in x, half width 1.7 in z.
static_assert(fitsInPlot(OFFICE.x, OFFICE.z, OFFICE_W * 0.5f, OFFICE_D * 0.5f),
              "office outside plot");
static_assert(fitsInPlot(FIRE_TRUCK.x, FIRE_TRUCK.z, 8.0f, 1.7f), "fire truck outside plot");

// ---- Fire hydrants: position and heading, each turned differently ----
constexpr int HYDRANT_COUNT = 5;
constexpr Placement HYDRANTS[HYDRANT_COUNT] = {
    {-15.0f, 5.0f, 0.0f},
    {-15.0f, 24.0f, 90.0f},
    {9.2f, 8.0f, 45.0f},
    {9.2f, 18.0f, 200.0f},
    {15.0f, -6.0f, 120.0f}};

// ---- Tree ring: back, left and right rows; the gate side stays open ----
constexpr int TREES_PER_SIDE = 4;
constexpr int TREE_COUNT = 3 * TREES_PER_SIDE;  // 12
constexpr float TREE_INSET = 2.5f;              // distance from the plot edge
constexpr float TREE_SCALE_MIN = 0.85f;
constexpr float TREE_SCALE_STEP = 0.075f;       // 5 sizes: 0.85 ... 1.15
constexpr float TREE_TRUNK_W = 0.35f;
constexpr float TREE_TRUNK_H = 2.4f;
constexpr float TREE_CROWN_R = 1.7f;
constexpr float TREE_CROWN_UP = 2.6f;
constexpr float TREE_CROWN_DOWN = 1.4f;
constexpr Color TREE_TRUNK = {0.35f, 0.24f, 0.14f};
constexpr Color TREE_LEAF = {0.20f, 0.45f, 0.20f};

// ---- Street lamps beside the entry sidewalk, constant spacing ----
constexpr int LAMP_COUNT = 6;
constexpr float LAMP_FIRST_Z = -4.0f;
constexpr float LAMP_SPACING = 7.0f;
constexpr float LAMP_X = ENTRY_PATH_X + PATH_HALF + 0.8f;  // just east of the sidewalk
constexpr float LAMP_HEIGHT = 5.0f;
constexpr float LAMP_ARM = 1.2f;  // reaches over the sidewalk (towards -x)
constexpr Color LAMP_GREY = {0.30f, 0.31f, 0.33f};
constexpr Color LAMP_LIGHT = {1.00f, 0.92f, 0.60f};

} // namespace team20