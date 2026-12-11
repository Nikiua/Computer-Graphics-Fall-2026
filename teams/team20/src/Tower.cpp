
#include "Tower.h"
#include "Layout.h"

namespace team20 {

using namespace citylab;

namespace {

void towerBox(float x, float y, float z,
              float w, float h, float d) {
    glPushMatrix();

    glTranslatef(x, y + h * 0.5f, z);
    glScalef(w, h, d);

    shapes::box(1.0f, 1.0f, 1.0f);

    glPopMatrix();
}

}

void drawTower() {

    glPushMatrix();

    glTranslatef(TOWER.x, 0.0f, TOWER.z);
    glRotatef(TOWER.rotY, 0.0f, 1.0f, 0.0f);

    glColor3f(0.35f, 0.35f, 0.35f);
    towerBox(0, 0, 0, 9, 0.5f, 9);

    glColor3f(0.78f, 0.24f, 0.19f);
    towerBox(0, 0.5f, 0, 6, 13, 6);

    glColor3f(0.94f, 0.94f, 0.92f);
    towerBox(0, 3.5f, 0, 6.5f, 0.5f, 6.5f);
    towerBox(0, 7.5f, 0, 6.5f, 0.5f, 6.5f);
    towerBox(0, 11.5f, 0, 6.5f, 0.5f, 6.5f);
// Training openings on the front side
    glColor3f(0.12f, 0.13f, 0.15f);
    towerBox(-1.5f, 5.0f, 3.05f, 1.2f, 1.5f, 0.15f);
    towerBox( 1.5f, 5.0f, 3.05f, 1.2f, 1.5f, 0.15f);
 
    glColor3f(0.35f, 0.35f, 0.35f);
    towerBox(0, 13.5f, 0, 8, 0.5f, 8);

    glColor3f(0.78f, 0.24f, 0.19f);
    towerBox(0, 14.0f, 0, 4, 1.0f, 4);

    glColor3f(0.94f, 0.94f, 0.92f);
    towerBox(0, 15.0f, 0, 5, 0.3f, 5);

    glPopMatrix();
}

}
