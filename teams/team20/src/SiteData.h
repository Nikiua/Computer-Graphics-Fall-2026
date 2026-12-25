#pragma once

#include "Layout.h"

namespace team20 {


// ---- Command building with a rooftop helipad ----
constexpr Placement COMMAND = {29.0f, 14.0f, 0.0f};
constexpr float CMD_WIDTH = 12.0f;
constexpr float CMD_DEPTH = 10.0f;
constexpr float CMD_FLOOR_H = 3.6f;
constexpr int CMD_FLOORS = 2;
constexpr float CMD_ROOF_Y = CMD_FLOOR_H * CMD_FLOORS;
constexpr float CMD_BAND_H = 0.4f;
constexpr float CMD_BAND_PROUD = 0.15f;

constexpr int CMD_COLS = 5;
constexpr float CMD_COL_PITCH = 2.2f;
constexpr float CMD_WIN_W = 1.6f;
constexpr float CMD_WIN_H = 1.8f;
constexpr float CMD_WIN_FRAME = 0.1f;
constexpr float CMD_WIN_DEPTH = 0.2f;
constexpr float CMD_WIN_LIFT = 0.03f;
constexpr float CMD_WIN_BASE = 0.9f;
constexpr float CMD_DOOR_W = 1.8f;
constexpr float CMD_DOOR_H = 2.5f;
constexpr float CMD_DOOR_DEPTH = 0.15f;

constexpr float CMD_CANOPY_W = 3.6f;
constexpr float CMD_CANOPY_DEPTH = 1.8f;
constexpr float CMD_CANOPY_Y = 3.0f;
constexpr float CMD_CANOPY_THICK = 0.2f;
constexpr float CMD_POST = 0.15f;

constexpr float CMD_SLAB = 0.3f;
constexpr float CMD_ROOF_OVER = 0.2f;
constexpr float CMD_PARAPET_H = 0.6f;
constexpr float CMD_PARAPET_T = 0.25f;

constexpr float HELI_RADIUS = 4.4f;
constexpr float HELI_RING = 0.3f;
constexpr int HELI_SLICES = 24;
constexpr float HELI_LIFT = 0.02f;
constexpr float HELI_ARM_LEN = 3.0f;
constexpr float HELI_BAR_W = 0.5f;
constexpr float HELI_GAP = 1.8f;
constexpr float HELI_MARK_H = 0.02f;

constexpr float CMD_PATH_Z = 22.0f;  // sidewalk from the gate path to the door

constexpr Color CMD_WALL = {0.82f, 0.83f, 0.85f};
constexpr Color CMD_BAND = {0.60f, 0.61f, 0.64f};
constexpr Color CMD_FRAME = {0.90f, 0.90f, 0.88f};
constexpr Color CMD_GLASS = {0.30f, 0.50f, 0.70f};
constexpr Color CMD_DOOR_DARK = {0.12f, 0.14f, 0.18f};
constexpr Color CMD_DOOR_NAVY = {0.08f, 0.12f, 0.35f};
constexpr Color CMD_RED = {0.78f, 0.24f, 0.19f};
constexpr Color HELI_YELLOW = {0.95f, 0.80f, 0.20f};
constexpr Color HELI_GREY = {0.35f, 0.36f, 0.38f};
constexpr Color HELI_WHITE = {0.95f, 0.95f, 0.95f};
constexpr Color CMD_PATH_COLOR = {0.60f, 0.52f, 0.40f};

// ---- Water tank: a surface of revolution about the y axis ----
constexpr float TANK_BASE_R = 2.35f;  // outer radius of the tank foot
constexpr float TANK_GAP = 0.05f;     // small gap so the two do not overlap
constexpr Placement TANK = {STATION.x - STATION_WIDTH * 0.5f - TANK_BASE_R - TANK_GAP,
                            STATION.z, 0.0f};
constexpr int TANK_SLICES = 20;
constexpr float TANK_TWO_PI = 6.2831853f;
constexpr int TANK_PROFILE_POINTS = 10;
// Profile (x = radius, y = height), bottom axis to top axis along the outside.
constexpr Vec2 TANK_PROFILE[TANK_PROFILE_POINTS] = {
    {0.00f, 0.00f}, {2.35f, 0.00f}, {2.35f, 0.30f}, {2.20f, 0.30f}, {2.20f, 3.00f},
    {2.30f, 3.00f}, {2.30f, 3.15f}, {2.00f, 3.60f}, {1.30f, 3.95f}, {0.00f, 4.15f}};
constexpr float TANK_COLLIDER_R = 2.4f;
constexpr float TANK_TOP = 4.2f;
constexpr Color TANK_RED = {0.75f, 0.20f, 0.16f};

}  // namespace team20