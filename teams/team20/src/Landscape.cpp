#include "Landscape.h"
#include <cmath>
#include "Layout.h"
#include "LandscapeData.h"

namespace team20 {

using namespace citylab;

namespace {

struct P {
    float x, y, z;
};

void setColor(const Color& c) {
    glColor3f(c.r, c.g, c.b);
}

// Box standing on y = 0.
void solidBox(float w, float h, float d) {
    glPushMatrix();
    glTranslatef(0.0f, h * 0.5f, 0.0f);
    glScalef(w, h, d);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

// Calculate the normal of a face.
void faceNormal(const P& a, const P& b, const P& c) {
    const float ux = b.x - a.x;
    const float uy = b.y - a.y;
    const float uz = b.z - a.z;

    const float vx = c.x - a.x;
    const float vy = c.y - a.y;
    const float vz = c.z - a.z;

    const float nx = uy * vz - uz * vy;
    const float ny = uz * vx - ux * vz;
    const float nz = ux * vy - uy * vx;

    const float len = std::sqrt(nx * nx + ny * ny + nz * nz);

    if (len > 0.0f) {
        glNormal3f(nx / len, ny / len, nz / len);
    }
}

void tri(const P& a, const P& b, const P& c) {
    faceNormal(a, b, c);
    glVertex3f(a.x, a.y, a.z);
    glVertex3f(b.x, b.y, b.z);
    glVertex3f(c.x, c.y, c.z);
}

void quad(const P& a, const P& b, const P& c, const P& d) {
    faceNormal(a, b, c);
    glVertex3f(a.x, a.y, a.z);
    glVertex3f(b.x, b.y, b.z);
    glVertex3f(c.x, c.y, c.z);
    glVertex3f(d.x, d.y, d.z);
}

// Custom shape 1: closed hexagonal bipyramid (12 triangular faces).
void drawBipyramid(float radius, float up, float down) {
    const int N = 6;
    P ring[N];

    for (int i = 0; i < N; ++i) {
        const float a = 6.2831853f * static_cast<float>(i) /
                        static_cast<float>(N);

        ring[i] = {
            radius * std::cos(a),
            0.0f,
            radius * std::sin(a)
        };
    }

    const P top = {0.0f, up, 0.0f};
    const P bottom = {0.0f, -down, 0.0f};

    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLES);

    for (int i = 0; i < N; ++i) {
        const int j = (i + 1) % N;
        tri(top, ring[j], ring[i]);
        tri(bottom, ring[i], ring[j]);
    }

    glEnd();
}

// Custom shape 2: closed square frustum.
void drawFrustum(float b, float t, float h) {
    const P b0 = {-b, 0.0f, b};
    const P b1 = {b, 0.0f, b};
    const P b2 = {b, 0.0f, -b};
    const P b3 = {-b, 0.0f, -b};

    const P t0 = {-t, h, t};
    const P t1 = {t, h, t};
    const P t2 = {t, h, -t};
    const P t3 = {-t, h, -t};

    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);

    quad(t0, t1, t2, t3);
    quad(b3, b2, b1, b0);
    quad(b0, b1, t1, t0);
    quad(b2, b3, t3, t2);
    quad(b3, b0, t0, t3);
    quad(b1, b2, t2, t1);

    glEnd();
}

// ---------------- Trees ----------------

void drawTree(float x, float z, float scale, float rotY) {
    glPushMatrix();

    glTranslatef(x, 0.0f, z);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);
    glScalef(scale, scale, scale);

    setColor(TREE_TRUNK);
    solidBox(TREE_TRUNK_W, TREE_TRUNK_H, TREE_TRUNK_W);

    setColor(TREE_LEAF);
    glTranslatef(
        0.0f,
        TREE_TRUNK_H + TREE_CROWN_DOWN - 0.4f,
        0.0f
    );

    drawBipyramid(TREE_CROWN_R, TREE_CROWN_UP, TREE_CROWN_DOWN);

    glPopMatrix();
}

void placeTree(int i, float x, float z) {
    const float scale =
        TREE_SCALE_MIN +
        TREE_SCALE_STEP * static_cast<float>((i * 7) % 5);

    drawTree(x, z, scale, 53.0f * static_cast<float>(i));
}

// ---------------- Street lamps ----------------

void drawLamp() {
    setColor(LAMP_GREY);
    drawFrustum(0.30f, 0.14f, 0.50f);

    // Vertical pole
    glPushMatrix();
    glTranslatef(0.0f, 0.50f, 0.0f);
    solidBox(0.14f, LAMP_HEIGHT - 0.50f, 0.14f);
    glPopMatrix();

    // Arm
    glPushMatrix();
    glTranslatef(-LAMP_ARM * 0.5f, LAMP_HEIGHT - 0.05f, 0.0f);
    solidBox(LAMP_ARM, 0.10f, 0.10f);
    glPopMatrix();

    // Lamp head
    glPushMatrix();
    glTranslatef(-LAMP_ARM, LAMP_HEIGHT - 0.10f, 0.0f);

    solidBox(0.50f, 0.16f, 0.30f);

    setColor(LAMP_LIGHT);
    glTranslatef(0.0f, -0.03f, 0.0f);
    solidBox(0.40f, 0.04f, 0.22f);

    glPopMatrix();
}

// ---------------- Staff parking lot ----------------

void rectCorners(float x0, float z0, float x1, float z1, float y) {
    glPushMatrix();

    glTranslatef(
        (x0 + x1) * 0.5f,
        y,
        (z0 + z1) * 0.5f
    );

    shapes::plane(x1 - x0, z1 - z0);

    glPopMatrix();
}

// Wheel axis along z.
void drawWheel() {
    glPushMatrix();

    glTranslatef(0.0f, 0.0f, -CAR_WHEEL_W * 0.5f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);

    shapes::cylinder(CAR_WHEEL_R, CAR_WHEEL_W, 10);

    glPopMatrix();
}

// Staff car in its own frame.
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

            glTranslatef(
                static_cast<float>(sx) * CAR_WHEEL_X,
                CAR_WHEEL_R,
                static_cast<float>(sz) * CAR_WIDTH * 0.5f
            );

            drawWheel();

            glPopMatrix();
        }
    }
}

// ---------------- Planters ----------------

void drawPlanter(const PlanterSpec& p) {
    setColor(PLANTER_STONE);
    solidBox(p.w, PLANTER_H, p.d);

    setColor(SOIL);

    glPushMatrix();
    glTranslatef(0.0f, PLANTER_H, 0.0f);

    solidBox(
        p.w - 2.0f * PLANTER_WALL,
        PLANTER_SOIL_H,
        p.d - 2.0f * PLANTER_WALL
    );

    glPopMatrix();

    int bushes = static_cast<int>(p.w / BUSH_SPACING);
    if (bushes < 1) bushes = 1;

    for (int i = 0; i < bushes; ++i) {
        const float x =
            (static_cast<float>(i) -
             static_cast<float>(bushes - 1) * 0.5f) * BUSH_SPACING;

        glPushMatrix();

        glTranslatef(x, PLANTER_H + BUSH_R * 0.5f, 0.0f);

        setColor((i % 2 == 0) ? BUSH_GREEN : BUSH_LIGHT);

        glScalef(1.0f, BUSH_SQUASH, 1.0f);
        shapes::sphere(BUSH_R, 8, 6);

        glPopMatrix();
    }
}

// ---------------- Staff parking lot ----------------

void drawStaffLot() {
    setColor(LOT_ASPHALT);

    rectCorners(
        STAFF_LOT_X0,
        STAFF_LOT_Z0,
        STAFF_LOT_X1,
        STAFF_LOT_Z1,
        ASPHALT_Y
    );

    setColor(LOT_LINE);

    for (int i = 0; i < STAFF_LINE_COUNT; ++i) {
        const float z =
            STAFF_LOT_Z0 + STAFF_FIRST_LINE +
            static_cast<float>(i) * STAFF_SLOT_PITCH;

        rectCorners(
            STAFF_LOT_X0,
            z - LINE_WIDTH * 0.5f,
            STAFF_LOT_X0 + STAFF_STALL_DEPTH,
            z + LINE_WIDTH * 0.5f,
            MARKING_Y
        );

        rectCorners(
            STAFF_LOT_X1 - STAFF_STALL_DEPTH,
            z - LINE_WIDTH * 0.5f,
            STAFF_LOT_X1,
            z + LINE_WIDTH * 0.5f,
            MARKING_Y
        );
    }

    // Parked staff cars
    for (int i = 0; i < CAR_COUNT; ++i) {
        const CarSpec& car = CARS[i];

        const float x =
            (car.side < 0)
                ? STAFF_LOT_X0 + STAFF_STALL_DEPTH * 0.5f
                : STAFF_LOT_X1 - STAFF_STALL_DEPTH * 0.5f;

        const float z =
            STAFF_LOT_Z0 + STAFF_FIRST_LINE +
            (static_cast<float>(car.slot) + 0.5f) * STAFF_SLOT_PITCH;

        glPushMatrix();

        glTranslatef(x, ASPHALT_Y, z);
        drawCar(car.color);

        glPopMatrix();
    }
}

}

// ---------------- Public functions ----------------

void drawTrees(const PlotInfo& plot) {
    const float hx = plot.width * 0.5f - TREE_INSET;
    const float hz = plot.depth * 0.5f - TREE_INSET;

    const float backStep =
        2.0f * hx / static_cast<float>(TREES_PER_SIDE - 1);

    const float sideStep =
        2.0f * hz / static_cast<float>(TREES_PER_SIDE + 1);

    int i = 0;

    // Back row
    for (int k = 0; k < TREES_PER_SIDE; ++k) {
        placeTree(
            i++,
            -hx + static_cast<float>(k) * backStep,
            -hz
        );
    }

    // Left and right rows
    for (int k = 1; k <= TREES_PER_SIDE; ++k) {
        const float z = -hz + static_cast<float>(k) * sideStep;

        placeTree(i++, -hx, z);
        placeTree(i++, hx, z);
    }
}

void drawStreetLamps() {
    for (int i = 0; i < LAMP_COUNT; ++i) {
        glPushMatrix();

        glTranslatef(
            LAMP_X,
            0.0f,
            LAMP_FIRST_Z + static_cast<float>(i) * LAMP_SPACING
        );

        drawLamp();

        glPopMatrix();
    }
}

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

} // namespace team20
