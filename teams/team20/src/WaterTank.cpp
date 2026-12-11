#include "WaterTank.h"

#include <cmath>

#include "SiteData.h"

namespace team20 {

using namespace citylab;

namespace {

struct Vec3 {
    float x;
    float y;
    float z;
};

// The profile point (r, y, 0) turned by theta (radians) with the matrix Ry:
// x' = r cos(theta), z' = -r sin(theta).
Vec3 turnAboutY(float r, float y, float theta) {
    return {r * std::cos(theta), y, -r * std::sin(theta)};
}

// Tank surface in its own frame: one quad per profile segment and slice.
void drawTankSurface() {
    const float step = TANK_TWO_PI / static_cast<float>(TANK_SLICES);

    glColor3f(TANK_RED.r, TANK_RED.g, TANK_RED.b);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (int s = 0; s + 1 < TANK_PROFILE_POINTS; ++s) {
        const Vec2& a = TANK_PROFILE[s];
        const Vec2& b = TANK_PROFILE[s + 1];

        // Outward normal in the profile plane is (dy, -dr).
        const float dr = b.x - a.x;
        const float dy = b.y - a.y;
        const float len = std::sqrt(dr * dr + dy * dy);
        const float nr = dy / len;
        const float ny = -dr / len;

        for (int i = 0; i < TANK_SLICES; ++i) {
            const float t0 = static_cast<float>(i) * step;
            const float t1 = static_cast<float>(i + 1) * step;
            const float tm = (t0 + t1) * 0.5f;
            glNormal3f(nr * std::cos(tm), ny, -nr * std::sin(tm));

            // Counter-clockwise seen from outside.
            const Vec3 p0 = turnAboutY(a.x, a.y, t0);
            const Vec3 p1 = turnAboutY(a.x, a.y, t1);
            const Vec3 p2 = turnAboutY(b.x, b.y, t1);
            const Vec3 p3 = turnAboutY(b.x, b.y, t0);
            glVertex3f(p0.x, p0.y, p0.z);
            glVertex3f(p1.x, p1.y, p1.z);
            glVertex3f(p2.x, p2.y, p2.z);
            glVertex3f(p3.x, p3.y, p3.z);
        }
    }
    glEnd();
}

}  // namespace

void drawWaterTank() {
    glPushMatrix();
    glTranslatef(TANK.x, 0.0f, TANK.z);
    glRotatef(TANK.rotY, 0.0f, 1.0f, 0.0f);
    drawTankSurface();
    glPopMatrix();
}

}  // namespace team20