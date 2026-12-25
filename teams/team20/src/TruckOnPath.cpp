#include "TruckOnPath.h"

#include <cmath>

#include "Layout.h"
#include "Vehicles.h"

namespace team20 {

using namespace citylab;
using namespace pathdetail;

namespace {

constexpr float STALL_X_M = FIRE_TRUCK.x;
constexpr float STALL_Z_M = FIRE_TRUCK.z;

constexpr float OUT_LANE_X_M = 2.0f;       // driving towards the gate
constexpr float RETURN_LANE_X_M = -7.0f;   // driving back
constexpr float BEND_END_Z_M = 30.0f;      // exit bend from the stall ends here
constexpr float TURN_START_Z_M = 39.0f;    // U-turn starts here (gate is at PLOT_HALF_Z = 50)
// Garage: the middle bay of the station (door in the front wall).
constexpr int GARAGE_BAY_INDEX = 1;
constexpr float GARAGE_X_M = STATION.x + BAY_X[GARAGE_BAY_INDEX];
constexpr float DOOR_PLANE_Z_M = STATION.z + STATION_DEPTH * 0.5f;  // front wall
constexpr float GARAGE_STOP_HANDLE_M = 5.0f;
constexpr float TRUCK_HALF_LENGTH_M = 3.8f;  // bumper side
constexpr float DOOR_CLEARANCE_M = 0.3f;
// The folded ladder lies on the roof and its basket reaches 8.56 m behind the truck centre
// (hinge 1.25 + lower ladder 6 + extension offset/arm 1.31), far past the rear bumper. The
// truck must park deep enough that this tail is inside the building.
constexpr float STOWED_TAIL_M = 8.6f;
constexpr float TAIL_MARGIN_M = 1.0f;
constexpr float GARAGE_PARK_Z_M = DOOR_PLANE_Z_M - STOWED_TAIL_M - TAIL_MARGIN_M;  // truck centre inside
static_assert(GARAGE_PARK_Z_M - TRUCK_HALF_LENGTH_M > STATION.z - STATION_DEPTH * 0.5f,
              "nose would poke through the back wall");
constexpr float LADDER_RELEASE_AFTER_CLEAR_M = 3.0f;  // backed out this far before the ladder rises

// The truck backs into its stall along a quarter turn that ends exactly in the garage lane.
constexpr float REVERSE_RADIUS_M = GARAGE_X_M - STALL_X_M;
constexpr float EXIT_HANDLE_M = 8.0f;      // handle lengths (they set how the curve bends)
constexpr float BEND_HANDLE_M = 3.0f;
constexpr float STOP_HANDLE_M = 7.0f;
constexpr float QUARTER_ARC_K = 0.5523f;   // quarter circle approximated by one cubic

// Turning point C: the truck stops here facing -z, then backs into the stall.
constexpr float TURN_POINT_X_M = STALL_X_M + REVERSE_RADIUS_M;
constexpr float TURN_POINT_Z_M = STALL_Z_M - REVERSE_RADIUS_M;

// ---- Speeds (metres, seconds) ----
constexpr float CRUISE_SPEED_MPS = 7.0f;
constexpr float CRUISE_ACCEL_MPS2 = 2.5f;
constexpr float REVERSE_SPEED_MPS = 2.5f;
constexpr float REVERSE_ACCEL_MPS2 = 1.5f;
constexpr float HOLD_DURATION_S = 1.0f;  // standing still at C before backing up
constexpr float GARAGE_IN_SPEED_MPS = 6.0f;
constexpr float GARAGE_IN_ACCEL_MPS2 = 2.0f;
constexpr float GARAGE_OUT_SPEED_MPS = 5.0f;  // backing out
constexpr float GARAGE_OUT_ACCEL_MPS2 = 2.0f;
constexpr float GARAGE_PREP_S = 2.5f;         // door opens and ladder folds before the truck moves

constexpr float RAD_TO_DEG = 57.2957795f;
constexpr char PATH_KEY = 'b';
constexpr char LAUNCH_KEY = 'l';
constexpr char GARAGE_IN_KEY = 'i';
constexpr char GARAGE_OUT_KEY = 'o';

// ---- Overlay ----
constexpr int CURVE_SAMPLES_PER_SEGMENT = 40;
constexpr float OVERLAY_Y_M = 0.06f;  // above the road markings (0.04)
constexpr float OVERLAY_LINE_WIDTH_PX = 2.0f;
constexpr float OVERLAY_POINT_SIZE_PX = 7.0f;

// Middle bay door. The copy is drawn in front of the static door (its slats end 0.255 m in front
// of the wall), so it fully hides it while it moves.
constexpr float DOOR_OPEN_S = 2.0f;             // time to roll fully up (or down)
constexpr float DOOR_OPENING_OFFSET_M = 0.29f;  // dark opening (the station is a solid block)
constexpr float DOOR_LEAF_OFFSET_M = 0.32f;     // leaf centre
constexpr float DOOR_LEAF_THICKNESS_M = 0.04f;
constexpr float DOOR_SLAT_OFFSET_M = 0.355f;
constexpr float DOOR_SLAT_DEPTH_M = 0.03f;
constexpr float DOOR_FRAME_OFFSET_M = 0.31f;
constexpr float DOOR_FRAME_DEPTH_M = 0.04f;
constexpr float OPENING_R = 0.03f;
constexpr float OPENING_G = 0.03f;
constexpr float OPENING_B = 0.04f;

void setColor(const Color& c) { glColor3f(c.r, c.g, c.b); }

// Box with its base on y = 0 of the current frame.
void solidBox(float w, float h, float d) {
    glPushMatrix();
    glTranslatef(0.0f, h * 0.5f, 0.0f);
    glScalef(w, h, d);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

// Cubic Bernstein form: B(t) = u^3 P0 + 3u^2 t P1 + 3u t^2 P2 + t^3 P3, u = 1 - t.
Point2 bezier(const Curve& c, float t) {
    const float u = 1.0f - t;
    const float b0 = u * u * u;
    const float b1 = 3.0f * u * u * t;
    const float b2 = 3.0f * u * t * t;
    const float b3 = t * t * t;
    return {b0 * c.p[0].x + b1 * c.p[1].x + b2 * c.p[2].x + b3 * c.p[3].x,
            b0 * c.p[0].z + b1 * c.p[1].z + b2 * c.p[2].z + b3 * c.p[3].z};
}

// B'(t) = 3u^2 (P1-P0) + 6ut (P2-P1) + 3t^2 (P3-P2); points along the direction of travel.
Point2 bezierDerivative(const Curve& c, float t) {
    const float u = 1.0f - t;
    const float a = 3.0f * u * u;
    const float b = 6.0f * u * t;
    const float d = 3.0f * t * t;
    return {a * (c.p[1].x - c.p[0].x) + b * (c.p[2].x - c.p[1].x) + d * (c.p[3].x - c.p[2].x),
            a * (c.p[1].z - c.p[0].z) + b * (c.p[2].z - c.p[1].z) + d * (c.p[3].z - c.p[2].z)};
}

// Fill the arc-length table (polyline length at t = i / TABLE_STEPS).
void buildTable(Curve& c) {
    c.cum[0] = 0.0f;
    Point2 prev = bezier(c, 0.0f);
    for (int i = 1; i <= TABLE_STEPS; ++i) {
        const Point2 q = bezier(c, static_cast<float>(i) / static_cast<float>(TABLE_STEPS));
        c.cum[i] = c.cum[i - 1] + std::hypot(q.x - prev.x, q.z - prev.z);
        prev = q;
    }
    c.length = c.cum[TABLE_STEPS];
}

// Parameter t at which the curve has travelled the distance d (linear inside a table step).
float tAtDistance(const Curve& c, float d) {
    if (d <= 0.0f) return 0.0f;
    if (d >= c.length) return 1.0f;
    int i = 0;
    while (i < TABLE_STEPS - 1 && c.cum[i + 1] < d) ++i;
    const float span = c.cum[i + 1] - c.cum[i];
    const float f = span > 0.0f ? (d - c.cum[i]) / span : 0.0f;
    return (static_cast<float>(i) + f) / static_cast<float>(TABLE_STEPS);
}

void finishRoute(Route& r) {
    r.length = 0.0f;
    for (int i = 0; i < r.count; ++i) {
        buildTable(r.curve[i]);
        r.length += r.curve[i].length;
    }
}

// Position and tangent after travelling the distance d along the whole route.
void sampleRoute(const Route& r, float d, Point2& pos, Point2& tangent) {
    if (d < 0.0f) d = 0.0f;
    if (d > r.length) d = r.length;
    int i = 0;
    float start = 0.0f;
    while (i < r.count - 1 && d > start + r.curve[i].length) {
        start += r.curve[i].length;
        ++i;
    }
    const float t = tAtDistance(r.curve[i], d - start);
    pos = bezier(r.curve[i], t);
    tangent = bezierDerivative(r.curve[i], t);
}

// ---- Speed profile: accelerate, cruise, brake; starts and ends at rest. ----
float profileTotalS(float length, float v, float a) {
    const float rampDist = v * v / (2.0f * a);
    if (2.0f * rampDist >= length) return 2.0f * std::sqrt(length / a);  // never reaches v
    return 2.0f * v / a + (length - 2.0f * rampDist) / v;
}

float profileDistance(float length, float v, float a, float t) {
    const float total = profileTotalS(length, v, a);
    if (t <= 0.0f) return 0.0f;
    if (t >= total) return length;
    const float rampDist = v * v / (2.0f * a);
    if (2.0f * rampDist >= length) {
        const float peak = std::sqrt(length / a);
        if (t < peak) return 0.5f * a * t * t;
        const float rest = total - t;
        return length - 0.5f * a * rest * rest;
    }
    const float rampS = v / a;
    if (t < rampS) return 0.5f * a * t * t;
    if (t < total - rampS) return rampDist + v * (t - rampS);
    const float rest = total - t;
    return length - 0.5f * a * rest * rest;
}

// Segment from joint i to joint i+1 given unit tangents and handle lengths at the joints.
// P1 = J_i + h_i * dir_i, P2 = J_(i+1) - h_(i+1) * dir_(i+1). The same handle vector is used on
// both sides of a joint, so P3 - P2 = Q1 - Q0 there: the join is C1.
Curve hermiteCurve(Point2 a, Point2 da, float ha, Point2 b, Point2 db, float hb) {
    Curve c;
    c.p[0] = a;
    c.p[1] = {a.x + da.x * ha, a.z + da.z * ha};
    c.p[2] = {b.x - db.x * hb, b.z - db.z * hb};
    c.p[3] = b;
    return c;
}

}  // namespace

TruckOnPath::TruckOnPath() {
    // Outward route, five joints:
    //   J0 stall (heading +x) -> J1 end of the exit bend (heading +z) -> J2 start of the U-turn
    //   -> J3 end of the U-turn (heading -z) -> J4 = turning point C (heading -z).
    const float uHandle = (4.0f / 3.0f) * (OUT_LANE_X_M - RETURN_LANE_X_M) * 0.5f;  // half circle
    const Point2 joint[5] = {{STALL_X_M, STALL_Z_M},
                             {OUT_LANE_X_M, BEND_END_Z_M},
                             {OUT_LANE_X_M, TURN_START_Z_M},
                             {RETURN_LANE_X_M, TURN_START_Z_M},
                             {TURN_POINT_X_M, TURN_POINT_Z_M}};
    const Point2 dir[5] = {{1.0f, 0.0f}, {0.0f, 1.0f}, {0.0f, 1.0f}, {0.0f, -1.0f}, {0.0f, -1.0f}};
    const float handle[5] = {EXIT_HANDLE_M, BEND_HANDLE_M, uHandle, uHandle, STOP_HANDLE_M};

    out_.count = 4;
    for (int i = 0; i < 4; ++i) {
        out_.curve[i] = hermiteCurve(joint[i], dir[i], handle[i], joint[i + 1], dir[i + 1], handle[i + 1]);
    }
    finishRoute(out_);

    // Backing route: the exit quarter turn, drawn from the stall (+x) to C (-z). The truck
    // drives it backwards, so it keeps its nose along this curve's tangent.
    const float k = QUARTER_ARC_K * REVERSE_RADIUS_M;
    back_.count = 1;
    back_.curve[0] = hermiteCurve({STALL_X_M, STALL_Z_M}, {1.0f, 0.0f}, k,
                                  {TURN_POINT_X_M, TURN_POINT_Z_M}, {0.0f, -1.0f}, k);
    finishRoute(back_);

    // Garage route: the same quarter turn out of the stall, then straight into the bay.
    // The straight curve leaves C with the handle the quarter turn arrives with: C1 at C.
    in_.count = 2;
    in_.curve[0] = back_.curve[0];
    in_.curve[1] = hermiteCurve({TURN_POINT_X_M, TURN_POINT_Z_M}, {0.0f, -1.0f}, k,
                                {GARAGE_X_M, GARAGE_PARK_Z_M}, {0.0f, -1.0f}, GARAGE_STOP_HANDLE_M);
    finishRoute(in_);
    const float quarterTurnLength = in_.curve[0].length;
    doorEnterDistM_ =
        quarterTurnLength + (TURN_POINT_Z_M - (DOOR_PLANE_Z_M + TRUCK_HALF_LENGTH_M + DOOR_CLEARANCE_M));
    // "Inside" means the ladder tail has passed the door plane, not just the rear bumper.
    doorInsideDistM_ =
        quarterTurnLength + (TURN_POINT_Z_M - (DOOR_PLANE_Z_M - STOWED_TAIL_M - DOOR_CLEARANCE_M));
    garageInDurationS_ = profileTotalS(in_.length, GARAGE_IN_SPEED_MPS, GARAGE_IN_ACCEL_MPS2);
    garageOutDurationS_ = profileTotalS(in_.length, GARAGE_OUT_SPEED_MPS, GARAGE_OUT_ACCEL_MPS2);

    driveDurationS_ = profileTotalS(out_.length, CRUISE_SPEED_MPS, CRUISE_ACCEL_MPS2);
    reverseDurationS_ = profileTotalS(back_.length, REVERSE_SPEED_MPS, REVERSE_ACCEL_MPS2);
    reset();
}

void TruckOnPath::placeTruck() {
    Point2 pos;
    Point2 tan;
    routeDistM_ = 0.0f;
    switch (phase_) {
        case Phase::Parked:
        case Phase::GaragePrep:
            sampleRoute(back_, 0.0f, pos, tan);
            break;
        case Phase::GarageIn:
            routeDistM_ = profileDistance(in_.length, GARAGE_IN_SPEED_MPS, GARAGE_IN_ACCEL_MPS2, phaseTimeS_);
            sampleRoute(in_, routeDistM_, pos, tan);
            break;
        case Phase::Garaged:
        case Phase::GarageExitPrep:
            routeDistM_ = in_.length;
            sampleRoute(in_, routeDistM_, pos, tan);
            break;
        case Phase::GarageOut:
            // Backing out is the way in, played backwards; the nose keeps pointing along the route.
            routeDistM_ = in_.length - profileDistance(in_.length, GARAGE_OUT_SPEED_MPS,
                                                       GARAGE_OUT_ACCEL_MPS2, phaseTimeS_);
            sampleRoute(in_, routeDistM_, pos, tan);
            break;
        case Phase::Driving:
            sampleRoute(out_, profileDistance(out_.length, CRUISE_SPEED_MPS, CRUISE_ACCEL_MPS2, phaseTimeS_),
                        pos, tan);
            break;
        case Phase::Holding:
            sampleRoute(out_, out_.length, pos, tan);
            break;
        case Phase::Reversing: {
            // Distance from the stall: back_.length at the start, 0 when parked.
            const float travelled =
                profileDistance(back_.length, REVERSE_SPEED_MPS, REVERSE_ACCEL_MPS2, phaseTimeS_);
            sampleRoute(back_, back_.length - travelled, pos, tan);
            break;
        }
    }
    x_ = pos.x;
    z_ = pos.z;
    // The truck's nose is +z in its own frame; Ry(a) maps +z to (sin a, cos a), so the heading
    // that points the nose along the tangent is atan2(tx, tz).
    headingDeg_ = std::atan2(tan.x, tan.z) * RAD_TO_DEG;
}

void TruckOnPath::update(const Frame& frame) {
    const float dt = static_cast<float>(frame.dt);
    switch (phase_) {
        case Phase::Parked:
            break;
        case Phase::Driving:
            phaseTimeS_ += dt;
            if (phaseTimeS_ >= driveDurationS_) {
                phase_ = Phase::Holding;
                phaseTimeS_ = 0.0f;
            }
            break;
        case Phase::Holding:
            phaseTimeS_ += dt;
            if (phaseTimeS_ >= HOLD_DURATION_S) {
                phase_ = Phase::Reversing;
                phaseTimeS_ = 0.0f;
            }
            break;
        case Phase::Reversing:
            phaseTimeS_ += dt;
            if (phaseTimeS_ >= reverseDurationS_) {
                phase_ = Phase::Parked;
                phaseTimeS_ = 0.0f;
            }
            break;
        case Phase::GaragePrep:
            phaseTimeS_ += dt;
            if (phaseTimeS_ >= GARAGE_PREP_S) {
                phase_ = Phase::GarageIn;
                phaseTimeS_ = 0.0f;
            }
            break;
        case Phase::GarageIn:
            phaseTimeS_ += dt;
            if (phaseTimeS_ >= garageInDurationS_) {
                phase_ = Phase::Garaged;
                phaseTimeS_ = 0.0f;
            }
            break;
        case Phase::Garaged:
            break;
        case Phase::GarageExitPrep:
            phaseTimeS_ += dt;
            if (phaseTimeS_ >= GARAGE_PREP_S) {
                phase_ = Phase::GarageOut;
                phaseTimeS_ = 0.0f;
            }
            break;
        case Phase::GarageOut:
            phaseTimeS_ += dt;
            if (phaseTimeS_ >= garageOutDurationS_) {
                phase_ = Phase::Parked;
                phaseTimeS_ = 0.0f;
            }
            break;
    }
    placeTruck();
    // Door: move towards the wanted state at a fixed rate, from wherever it is now.
    const float doorStep = dt / DOOR_OPEN_S;
    doorOpen_ = bayDoorWanted() ? std::fmin(1.0f, doorOpen_ + doorStep) : std::fmax(0.0f, doorOpen_ - doorStep);
    // The ladder rises again once the truck has backed well clear of the door.
    if (phase_ == Phase::GarageOut) {
        ladder_.setStowed(routeDistM_ >= doorEnterDistM_ - LADDER_RELEASE_AFTER_CLEAR_M);
    }
    ladder_.update(frame);
}

void TruckOnPath::reset() {
    phase_ = Phase::Parked;
    phaseTimeS_ = 0.0f;
    doorOpen_ = 0.0f;
    showPath_ = false;
    placeTruck();
    ladder_.reset();
}

bool TruckOnPath::bayDoorWanted() const {
    switch (phase_) {
        case Phase::GaragePrep:
        case Phase::GarageExitPrep:
            return true;
        case Phase::GarageIn:
            return routeDistM_ < doorInsideDistM_;  // closes once the truck is fully inside
        case Phase::GarageOut:
            return routeDistM_ >= doorEnterDistM_;  // closes once the nose is clear of the door
        default:
            return false;
    }
}

void TruckOnPath::onKey(int key) {
    if (key == PATH_KEY) showPath_ = !showPath_;
    // A trip can only start from the stall; the key is ignored while the truck is on its way.
    if (key == LAUNCH_KEY && phase_ == Phase::Parked) {
        phase_ = Phase::Driving;
        phaseTimeS_ = 0.0f;
    }
    if (key == GARAGE_IN_KEY && phase_ == Phase::Parked) {
        phase_ = Phase::GaragePrep;
        phaseTimeS_ = 0.0f;
        ladder_.setStowed(true);
    }
    if (key == GARAGE_OUT_KEY && phase_ == Phase::Garaged) {
        phase_ = Phase::GarageExitPrep;
        phaseTimeS_ = 0.0f;
    }
    ladder_.onKey(key);
}

void TruckOnPath::buildBodyList() const {
    bodyList_ = glGenLists(1);
    glNewList(bodyList_, GL_COMPILE);
    drawTruckBody();
    glEndList();
    bodyBuilt_ = true;
}

void TruckOnPath::draw() const {
    if (!bodyBuilt_) buildBodyList();
    glEnable(GL_NORMALIZE);

    // Root of the truck hierarchy: everything below (body, ladder and its joints) moves with it.
    glPushMatrix();
    glTranslatef(x_, 0.0f, z_);
    glRotatef(headingDeg_, 0.0f, 1.0f, 0.0f);
    glCallList(bodyList_);
    ladder_.draw();
    glPopMatrix();

    if (doorOpen_ > 0.0f) drawGarageDoor();
    if (showPath_) drawPathOverlay();
}

// Copy of the middle bay door, drawn in front of the static one while it is not fully closed:
// dark opening, frame bars, and the leaf with its slats rolling up (the leaf gets shorter from
// below, so it looks wound up into the lintel).
void TruckOnPath::drawGarageDoor() const {
    const float e = doorOpen_ * doorOpen_ * (3.0f - 2.0f * doorOpen_);  // smoothstep easing
    const float leafBottom = e * BAY_HEIGHT;
    const float leafHeight = BAY_HEIGHT - leafBottom;
    const float wallZ = DOOR_PLANE_Z_M;
    const float halfW = BAY_WIDTH * 0.5f;

    glPushMatrix();
    glTranslatef(GARAGE_X_M, 0.0f, wallZ);

    // Dark opening
    glColor3f(OPENING_R, OPENING_G, OPENING_B);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(-halfW, 0.0f, DOOR_OPENING_OFFSET_M);
    glVertex3f(halfW, 0.0f, DOOR_OPENING_OFFSET_M);
    glVertex3f(halfW, BAY_HEIGHT, DOOR_OPENING_OFFSET_M);
    glVertex3f(-halfW, BAY_HEIGHT, DOOR_OPENING_OFFSET_M);
    glEnd();

    // Frame: two posts and the lintel
    setColor(DARK_RED);
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(static_cast<float>(side) * (halfW + BAY_FRAME * 0.5f), 0.0f, DOOR_FRAME_OFFSET_M);
        solidBox(BAY_FRAME, BAY_HEIGHT + BAY_FRAME, DOOR_FRAME_DEPTH_M);
        glPopMatrix();
    }
    glPushMatrix();
    glTranslatef(0.0f, BAY_HEIGHT, DOOR_FRAME_OFFSET_M);
    solidBox(BAY_WIDTH + 2.0f * BAY_FRAME, BAY_FRAME, DOOR_FRAME_DEPTH_M);
    glPopMatrix();

    // Leaf and slats, shortened from below as the door rolls up
    if (leafHeight > 0.001f) {
        setColor(DOOR_GREY);
        glPushMatrix();
        glTranslatef(0.0f, leafBottom, DOOR_LEAF_OFFSET_M);
        solidBox(BAY_WIDTH, leafHeight, DOOR_LEAF_THICKNESS_M);
        glPopMatrix();

        setColor(SLAT_GREY);
        for (int i = 1; i <= SLAT_COUNT; ++i) {
            const float y = leafBottom + leafHeight * static_cast<float>(i) / static_cast<float>(SLAT_COUNT + 1);
            glPushMatrix();
            glTranslatef(0.0f, y, DOOR_SLAT_OFFSET_M);
            solidBox(BAY_WIDTH, SLAT_THICKNESS, DOOR_SLAT_DEPTH_M);
            glPopMatrix();
        }
    }
    glPopMatrix();
}

void TruckOnPath::drawPathOverlay() const {
    const Route* routes[2] = {&out_, &back_};
    const float curveColor[2][3] = {{0.10f, 0.85f, 0.95f}, {0.85f, 0.40f, 0.95f}};

    glPushAttrib(GL_ENABLE_BIT | GL_LINE_BIT | GL_POINT_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);

    // The curves
    glLineWidth(OVERLAY_LINE_WIDTH_PX);
    for (int r = 0; r < 2; ++r) {
        glColor3f(curveColor[r][0], curveColor[r][1], curveColor[r][2]);
        for (int i = 0; i < routes[r]->count; ++i) {
            glBegin(GL_LINE_STRIP);
            for (int k = 0; k <= CURVE_SAMPLES_PER_SEGMENT; ++k) {
                const Point2 q = bezier(routes[r]->curve[i],
                                        static_cast<float>(k) / static_cast<float>(CURVE_SAMPLES_PER_SEGMENT));
                glVertex3f(q.x, OVERLAY_Y_M, q.z);
            }
            glEnd();
        }
    }

    // Control polygons
    glLineWidth(1.0f);
    glColor3f(1.00f, 0.85f, 0.10f);
    for (int r = 0; r < 2; ++r) {
        for (int i = 0; i < routes[r]->count; ++i) {
            glBegin(GL_LINE_STRIP);
            for (int k = 0; k < 4; ++k) {
                glVertex3f(routes[r]->curve[i].p[k].x, OVERLAY_Y_M, routes[r]->curve[i].p[k].z);
            }
            glEnd();
        }
    }

    // Control points
    glPointSize(OVERLAY_POINT_SIZE_PX);
    glColor3f(0.95f, 0.30f, 0.10f);
    glBegin(GL_POINTS);
    for (int r = 0; r < 2; ++r) {
        for (int i = 0; i < routes[r]->count; ++i) {
            for (int k = 0; k < 4; ++k) {
                glVertex3f(routes[r]->curve[i].p[k].x, OVERLAY_Y_M, routes[r]->curve[i].p[k].z);
            }
        }
    }
    glEnd();

    glPopAttrib();
}

}  // namespace team20
