#pragma once

namespace team20 {

// Office door (angle limit is OFFICE_DOOR_ANGLE in Layout.h, degrees)
constexpr int OFFICE_DOOR_KEY = 'o';
constexpr float OFFICE_DOOR_DURATION = 1.5f;  // seconds

// Bay doors: one cycle of staggered roll-up doors (all times in seconds)
constexpr float BAY_FIRST_DELAY = 0.0f;
constexpr float BAY_STAGGER = 0.6f;
constexpr float BAY_OPEN_DURATION = 1.8f;
constexpr float BAY_HOLD_OPEN = 3.0f;
constexpr float BAY_CLOSE_DURATION = 1.8f;
constexpr float BAY_CYCLE = 10.0f;
constexpr float BAY_ROLLED_SCALE = 0.12f;  // leaf height left when fully open
// Command building entrance door
constexpr int COMMAND_DOOR_KEY = 'p';
constexpr float COMMAND_DOOR_DURATION = 1.5f;  // seconds
constexpr float COMMAND_DOOR_ANGLE = -70.0f;   // degrees, negative opens towards +z
constexpr float COMMAND_LEAF_OFFSET = 0.15f;   // leaf distance in front of the wall
constexpr float COMMAND_LEAF_DEPTH = 0.08f;
}  // namespace team20