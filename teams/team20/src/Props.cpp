#include "Props.h"

#include <cmath>

#include <citylab/CityLab.h>

#include "Layout.h"

namespace team20 {

namespace {

void hydrantBox(float x, float y, float z,
                float sx, float sy, float sz,
                float r, float g, float b)
{
    glColor3f(r, g, b);

    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);

    glBegin(GL_QUADS);

    // Front
    glNormal3f(0, 0, 1);
    glVertex3f(-0.5f, -0.5f,  0.5f);
    glVertex3f( 0.5f, -0.5f,  0.5f);
    glVertex3f( 0.5f,  0.5f,  0.5f);
    glVertex3f(-0.5f,  0.5f,  0.5f);

    // Back
    glNormal3f(0, 0, -1);
    glVertex3f( 0.5f, -0.5f, -0.5f);
    glVertex3f(-0.5f, -0.5f, -0.5f);
    glVertex3f(-0.5f,  0.5f, -0.5f);
    glVertex3f( 0.5f,  0.5f, -0.5f);

    // Left
    glNormal3f(-1, 0, 0);
    glVertex3f(-0.5f, -0.5f, -0.5f);
    glVertex3f(-0.5f, -0.5f,  0.5f);
    glVertex3f(-0.5f,  0.5f,  0.5f);
    glVertex3f(-0.5f,  0.5f, -0.5f);

    // Right
    glNormal3f(1, 0, 0);
    glVertex3f(0.5f, -0.5f,  0.5f);
    glVertex3f(0.5f, -0.5f, -0.5f);
    glVertex3f(0.5f,  0.5f, -0.5f);
    glVertex3f(0.5f,  0.5f,  0.5f);

    // Top
    glNormal3f(0, 1, 0);
    glVertex3f(-0.5f, 0.5f,  0.5f);
    glVertex3f( 0.5f, 0.5f,  0.5f);
    glVertex3f( 0.5f, 0.5f, -0.5f);
    glVertex3f(-0.5f, 0.5f, -0.5f);

    // Bottom
    glNormal3f(0, -1, 0);
    glVertex3f(-0.5f, -0.5f, -0.5f);
    glVertex3f( 0.5f, -0.5f, -0.5f);
    glVertex3f( 0.5f, -0.5f,  0.5f);
    glVertex3f(-0.5f, -0.5f,  0.5f);

    glEnd();
    glPopMatrix();
}

void hydrantCylinder(float x, float y, float z,
                     float radius, float height,
                     float r, float g, float b)
{
    const int segments = 20;

    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(x, y, z);

    // Cylinder sides
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++) {
        float a = 2.0f * 3.1415926f * i / segments;
        float cx = cosf(a);
        float cz = sinf(a);

        glNormal3f(cx, 0, cz);
        glVertex3f(radius * cx, 0, radius * cz);
        glVertex3f(radius * cx, height, radius * cz);
    }
    glEnd();

    // Top cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 1, 0);
    glVertex3f(0, height, 0);

    for (int i = 0; i <= segments; i++) {
        float a = 2.0f * 3.1415926f * i / segments;
        glVertex3f(radius * cosf(a), height,
                   radius * sinf(a));
    }
    glEnd();

    // Bottom cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, -1, 0);
    glVertex3f(0, 0, 0);

    for (int i = segments; i >= 0; i--) {
        float a = 2.0f * 3.1415926f * i / segments;
        glVertex3f(radius * cosf(a), 0,
                   radius * sinf(a));
    }
    glEnd();

    glPopMatrix();
}

void drawHydrantModel()
{
    // Main body
    hydrantCylinder(0, 0.15f, 0, 0.28f, 0.95f,
                    0.78f, 0.025f, 0.025f);

    // Wide bottom base
    hydrantCylinder(0, 0.05f, 0, 0.36f, 0.16f,
                    0.18f, 0.18f, 0.18f);

    // Neck
    hydrantCylinder(0, 1.10f, 0, 0.20f, 0.18f,
                    0.78f, 0.025f, 0.025f);

    // Top cap
    hydrantCylinder(0, 1.27f, 0, 0.25f, 0.12f,
                    0.78f, 0.025f, 0.025f);

    // Side outlets
    // Outlets sit at the height of the hydrant body, not on the ground
    glPushMatrix();
    glTranslatef(0, 0.85f, 0);
    glRotatef(90, 0, 0, 1);

    hydrantCylinder(0, 0.18f, 0, 0.14f, 0.38f,
                    0.78f, 0.025f, 0.025f);

    hydrantCylinder(0, 0.53f, 0, 0.19f, 0.10f,
                    0.18f, 0.18f, 0.18f);

    glPopMatrix();

    glPushMatrix();
    glTranslatef(0, 0.85f, 0);
    glRotatef(-90, 0, 0, 1);

    hydrantCylinder(0, 0.18f, 0, 0.14f, 0.38f,
                    0.78f, 0.025f, 0.025f);

    hydrantCylinder(0, 0.53f, 0, 0.19f, 0.10f,
                    0.18f, 0.18f, 0.18f);

    glPopMatrix();

    // Top operating nut
    hydrantBox(0, 1.48f, 0, 0.18f, 0.10f, 0.18f,
               0.85f, 0.65f, 0.12f);

    // Small bolts on base
    for (int i = 0; i < 4; i++) {
        float a = i * 3.1415926f / 2.0f;
        hydrantCylinder(0.29f * cosf(a), 0.16f,
                        0.29f * sinf(a),
                        0.035f, 0.04f,
                        0.72f, 0.72f, 0.72f);
    }
}

} 

void drawFireHydrant(float x, float z, float rotY)
{
    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(rotY, 0, 1, 0);
    drawHydrantModel();
    glPopMatrix();
}

// Repeated function: all hydrants from the HYDRANTS table.
void drawHydrants()
{
    for (int i = 0; i < HYDRANT_COUNT; ++i) {
        drawFireHydrant(HYDRANTS[i].x, HYDRANTS[i].z, HYDRANTS[i].rotY);
    }
}

void drawFirefighterTrainingArea()
{
    glPushMatrix();
    glTranslatef(TRAINING_YARD.x, 0.0f, TRAINING_YARD.z);

    // Training ground
    hydrantBox(0, 0.05f, 0, YARD_WIDTH, 0.10f, YARD_DEPTH,
               0.34f, 0.36f, 0.32f);

    // White border markings
    hydrantBox(0, 0.12f, -5.8f, 15.0f, 0.04f, 0.12f,
               0.95f, 0.95f, 0.90f);
    hydrantBox(0, 0.12f, 5.8f, 15.0f, 0.04f, 0.12f,
               0.95f, 0.95f, 0.90f);
    hydrantBox(-7.4f, 0.12f, 0, 0.12f, 0.04f, 11.6f,
               0.95f, 0.95f, 0.90f);
    hydrantBox(7.4f, 0.12f, 0, 0.12f, 0.04f, 11.6f,
               0.95f, 0.95f, 0.90f);

    // Three jumping hurdles
    for (int i = 0; i < 3; i++) {
        float x = -4.5f + i * 4.5f;

        // Red vertical supports
        hydrantBox(x - 0.65f, 0.65f, -3.0f,
                   0.18f, 1.1f, 0.18f,
                   0.78f, 0.025f, 0.025f);

        hydrantBox(x + 0.65f, 0.65f, -3.0f,
                   0.18f, 1.1f, 0.18f,
                   0.78f, 0.025f, 0.025f);

        // Yellow horizontal bar
        hydrantBox(x, 1.1f, -3.0f,
                   1.5f, 0.14f, 0.18f,
                   0.95f, 0.72f, 0.12f);
    }

    // Climbing frame: two vertical posts
    const float frameHeight = 5.5f;

    // Two vertical posts
    for (int i = 0; i < 2; i++) {
        hydrantBox(4.5f + i * 2.0f,
               frameHeight / 2.0f,
               2.0f,
               0.18f, frameHeight, 0.18f,
               0.18f, 0.20f, 0.22f);
    }

    // Horizontal climbing bars
    for (int i = 0; i < 10; i++) {
        hydrantBox(5.5f, 0.45f + i * 0.48f, 2.0f,
                   2.0f, 0.12f, 0.12f,
                   0.85f, 0.35f, 0.08f);
    }

    // Training sign
    hydrantBox(0, 1.7f, 5.1f,
               4.0f, 1.3f, 0.18f,
               0.75f, 0.025f, 0.025f);

    // Sign supports
    hydrantBox(-1.6f, 0.75f, 5.1f,
               0.12f, 1.5f, 0.12f,
               0.18f, 0.18f, 0.18f);
    hydrantBox(1.6f, 0.75f, 5.1f,
               0.12f, 1.5f, 0.12f,
               0.18f, 0.18f, 0.18f);

    glPopMatrix();
}


} // namespace team20