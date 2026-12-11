#pragma once

#include "Layout.h"

namespace team20 {

// Staff parking lot on the left lawn
constexpr float STAFF_LOT_X0 = -37.0f;
constexpr float STAFF_LOT_X1 = -17.0f;
constexpr float STAFF_LOT_Z0 = 0.0f;
constexpr float STAFF_LOT_Z1 = 24.0f;
constexpr float STAFF_FIRST_LINE = 1.8f;  // first stall line, from the lot edge
constexpr float STAFF_SLOT_PITCH = 3.4f;
constexpr int STAFF_LINE_COUNT = 7;
constexpr float STAFF_STALL_DEPTH = 5.0f;
constexpr Color LOT_ASPHALT = {0.24f, 0.24f, 0.26f};
constexpr Color LOT_LINE = {0.95f, 0.95f, 0.95f};

// Cars: body, cabin and four wheels
constexpr float CAR_LENGTH = 4.2f;
constexpr float CAR_WIDTH = 1.8f;
constexpr float CAR_CLEARANCE = 0.25f;
constexpr float CAR_BODY_H = 0.8f;
constexpr float CAR_CABIN_H = 0.65f;
constexpr float CAR_CABIN_LENGTH = 2.2f;
constexpr float CAR_CABIN_SHIFT = -0.2f;
constexpr float CAR_WHEEL_R = 0.32f;
constexpr float CAR_WHEEL_W = 0.25f;
constexpr float CAR_WHEEL_X = 1.3f;
constexpr float CAR_CABIN_WIDTH_RATIO = 0.9f;
constexpr int WHEEL_SLICES = 10;
constexpr int BUSH_SLICES = 8;
constexpr int BUSH_STACKS = 6;
constexpr Color CAR_GLASS = {0.20f, 0.30f, 0.38f};
constexpr Color CAR_TYRE = {0.08f, 0.08f, 0.09f};

struct CarSpec {
    int slot;   // stall index along z
    int side;   // -1 = left column, +1 = right column
    Color color;
};
constexpr int CAR_COUNT = 3;
constexpr CarSpec CARS[CAR_COUNT] = {
    {1, -1, {0.45f, 0.47f, 0.50f}},
    {2, 1, {0.80f, 0.80f, 0.78f}},
    {4, -1, {0.30f, 0.33f, 0.38f}}};

// Planters (garden beds) around the lawns
constexpr float PLANTER_H = 0.35f;
constexpr float PLANTER_WALL = 0.2f;
constexpr float PLANTER_SOIL_H = 0.04f;
constexpr float BUSH_R = 0.7f;
constexpr float BUSH_SPACING = 1.5f;
constexpr float BUSH_SQUASH = 0.9f;
constexpr float FLOWER_R = 0.18f;
constexpr Color PLANTER_STONE = {0.62f, 0.62f, 0.60f};
constexpr Color SOIL = {0.33f, 0.22f, 0.14f};
constexpr Color BUSH_GREEN = {0.22f, 0.50f, 0.22f};
constexpr Color BUSH_LIGHT = {0.35f, 0.62f, 0.28f};
constexpr Color FLOWER_PINK = {0.90f, 0.40f, 0.60f};

struct PlanterSpec {
    float x;
    float z;
    float w;
    float d;
    float rotY;
};
constexpr int PLANTER_COUNT = 9;
constexpr PlanterSpec PLANTERS[PLANTER_COUNT] = {
    {-27.0f, -4.0f, 14.0f, 2.5f, 0.0f}, {-27.0f, 30.0f, 14.0f, 2.5f, 0.0f},
    {13.0f, 44.0f, 8.0f, 2.5f, 0.0f},   {26.0f, 44.0f, 10.0f, 2.5f, 0.0f},
    {24.0f, 6.0f, 16.0f, 2.5f, 0.0f},   {-18.0f, 44.0f, 8.0f, 2.5f, 0.0f},
    {-20.0f, -36.0f, 14.0f, 2.5f, 0.0f}, {0.0f, -36.0f, 14.0f, 2.5f, 0.0f},
    {20.0f, -36.0f, 14.0f, 2.5f, 0.0f}};
}// namespace team20
