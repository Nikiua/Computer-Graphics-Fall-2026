#include "Landscape.h"

#include <cmath>

#include "Layout.h"

namespace team20 {

using namespace citylab;

namespace {

struct P {
    float x, y, z;
};

void setColor(const Color& c) { glColor3f(c.r, c.g, c.b); }

// Box with unequal scale factors, standing on y = 0 of the current frame.
void solidBox(float w, float h, float d) {
    glPushMatrix();
    glTranslatef(0.0f, h * 0.5f, 0.0f);
    glScalef(w, h, d);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

// Unit normal of the face a, b, c (counter-clockwise seen from outside).
void faceNormal(const P& a, const P& b, const P& c) {
    const float ux = b.x - a.x, uy = b.y - a.y, uz = b.z - a.z;
    const float vx = c.x - a.x, vy = c.y - a.y, vz = c.z - a.z;
    const float nx = uy * vz - uz * vy;
    const float ny = uz * vx - ux * vz;
    const float nz = ux * vy - uy * vx;
    const float len = std::sqrt(nx * nx + ny * ny + nz * nz);
    if (len > 0.0f) glNormal3f(nx / len, ny / len, nz / len);
}

// Only called between glBegin(GL_TRIANGLES) and glEnd().
void tri(const P& a, const P& b, const P& c) {
    faceNormal(a, b, c);
    glVertex3f(a.x, a.y, a.z);
    glVertex3f(b.x, b.y, b.z);
    glVertex3f(c.x, c.y, c.z);
}

// Only called between glBegin(GL_QUADS) and glEnd().
void quad(const P& a, const P& b, const P& c, const P& d) {
    faceNormal(a, b, c);
    glVertex3f(a.x, a.y, a.z);
    glVertex3f(b.x, b.y, b.z);
    glVertex3f(c.x, c.y, c.z);
    glVertex3f(d.x, d.y, d.z);
}

// Hand-made shape 1: closed hexagonal bipyramid (12 triangular faces), centred on its ring.
// All faces are counter-clockwise seen from outside.
void drawBipyramid(float radius, float up, float down) {
    const int N = 6;
    P ring[N];
    for (int i = 0; i < N; ++i) {
        const float a = 6.2831853f * static_cast<float>(i) / static_cast<float>(N);
        ring[i] = {radius * std::cos(a), 0.0f, radius * std::sin(a)};
    }
    const P top = {0.0f, up, 0.0f};
    const P bottom = {0.0f, -down, 0.0f};

    glNormal3f(0.0f, 1.0f, 0.0f);  // default; each face then sets its own normal
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < N; ++i) {
        const int j = (i + 1) % N;
        tri(top, ring[j], ring[i]);      // upper face
        tri(bottom, ring[i], ring[j]);   // lower face
    }
    glEnd();
}

// Hand-made shape 2: closed square frustum (6 faces), base half-size b, top half-size t,
// standing on y = 0. Counter-clockwise seen from outside.
void drawFrustum(float b, float t, float h) {
    const P b0 = {-b, 0.0f, b}, b1 = {b, 0.0f, b}, b2 = {b, 0.0f, -b}, b3 = {-b, 0.0f, -b};
    const P t0 = {-t, h, t}, t1 = {t, h, t}, t2 = {t, h, -t}, t3 = {-t, h, -t};

    glNormal3f(0.0f, 1.0f, 0.0f);  // default; each face then sets its own normal
    glBegin(GL_QUADS);
    quad(t0, t1, t2, t3);  // top
    quad(b3, b2, b1, b0);  // bottom
    quad(b0, b1, t1, t0);  // front (+z)
    quad(b2, b3, t3, t2);  // back (-z)
    quad(b3, b0, t0, t3);  // left (-x)
    quad(b1, b2, t2, t1);  // right (+x)
    glEnd();
}

// ---- Trees ----

void drawTree(float x, float z, float scale, float rotY) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);
    glScalef(scale, scale, scale);

    setColor(TREE_TRUNK);
    solidBox(TREE_TRUNK_W, TREE_TRUNK_H, TREE_TRUNK_W);

    setColor(TREE_LEAF);
    glTranslatef(0.0f, TREE_TRUNK_H + TREE_CROWN_DOWN - 0.4f, 0.0f);
    drawBipyramid(TREE_CROWN_R, TREE_CROWN_UP, TREE_CROWN_DOWN);
    glPopMatrix();
}

// Index i gives a slightly different size and turn to every tree.
void placeTree(int i, float x, float z) {
    const float scale = TREE_SCALE_MIN + TREE_SCALE_STEP * static_cast<float>((i * 7) % 5);
    drawTree(x, z, scale, 53.0f * static_cast<float>(i));
}

// ---- Street lamp: origin on the ground, arm towards -x (over the sidewalk) ----

void drawLamp() {
    setColor(LAMP_GREY);
    drawFrustum(0.30f, 0.14f, 0.50f);

    glPushMatrix();
    glTranslatef(0.0f, 0.50f, 0.0f);
    solidBox(0.14f, LAMP_HEIGHT - 0.50f, 0.14f);
    glPopMatrix();

    // Arm and lamp head
    glPushMatrix();
    glTranslatef(-LAMP_ARM * 0.5f, LAMP_HEIGHT - 0.05f, 0.0f);
    solidBox(LAMP_ARM, 0.10f, 0.10f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-LAMP_ARM, LAMP_HEIGHT - 0.10f, 0.0f);
    solidBox(0.50f, 0.16f, 0.30f);
    setColor(LAMP_LIGHT);
    glTranslatef(0.0f, -0.03f, 0.0f);
    solidBox(0.40f, 0.04f, 0.22f);
    glPopMatrix();
}

}  // namespace

void drawTrees(const PlotInfo& plot) {
    const float hx = plot.width * 0.5f - TREE_INSET;
    const float hz = plot.depth * 0.5f - TREE_INSET;
    const float backStep = 2.0f * hx / static_cast<float>(TREES_PER_SIDE - 1);
    const float sideStep = 2.0f * hz / static_cast<float>(TREES_PER_SIDE + 1);

    int i = 0;
    for (int k = 0; k < TREES_PER_SIDE; ++k) {  // back row, corner to corner
        placeTree(i++, -hx + static_cast<float>(k) * backStep, -hz);
    }
    for (int k = 1; k <= TREES_PER_SIDE; ++k) {  // left and right rows, stop short of the gate
        const float z = -hz + static_cast<float>(k) * sideStep;
        placeTree(i++, -hx, z);
        placeTree(i++, hx, z);
    }
}

void drawStreetLamps() {
    for (int i = 0; i < LAMP_COUNT; ++i) {
        glPushMatrix();
        glTranslatef(LAMP_X, 0.0f, LAMP_FIRST_Z + static_cast<float>(i) * LAMP_SPACING);
        drawLamp();
        glPopMatrix();
    }
}

}  // namespace team20
