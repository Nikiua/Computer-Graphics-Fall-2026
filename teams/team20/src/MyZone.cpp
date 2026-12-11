// team20 - Fire Station

#include <citylab/CityLab.h>

#include "Ground.h"
#include "Station.h"
#include "Tower.h"
#include "Vehicles.h"
#include "Props.h"
namespace team20 {

using namespace citylab;

class MyZone : public Zone {
public:
    void init(Context& ctx) override {
        // Static geometry is built once into a display list.
        scenery_ = glGenLists(1);
        glNewList(scenery_, GL_COMPILE);
        drawScenery(ctx.plot());
        glEndList();

        ctx.log("hello from " + ctx.teamId() + " on plot " + ctx.plot().id);
    }

    void update(const Frame&) override {}  // phase 1 is static

    void draw(const Context&) const override { glCallList(scenery_); }

    void reset() override {}

    void onKey(int) override {}

private:
        void drawScenery(const PlotInfo& plot) const {
            drawGround(plot);
            drawStation();
            drawTower();
            drawFireTruck();
            drawSupportVehicle();
            drawFirefighterTrainingArea();
            team20::drawFireHydrant(-14.0f, 5.0f);
            team20::drawFireHydrant(8.0f, 5.0f);
            team20::drawFireHydrant(14.0f, -10.0f);
        }

    GLuint scenery_ = 0;
};

}  // namespace team20

CITYLAB_REGISTER_ZONE(team20::MyZone);