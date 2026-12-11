// team20 - Fire Station

#include <citylab/CityLab.h>

#include "Ground.h"
#include "Landscape.h"
#include "Layout.h"
#include "Props.h"
#include "Station.h"
#include "Tower.h"
#include "Vehicles.h"
#include "CommandBuilding.h"
#include "SiteData.h"
#include "WaterTank.h"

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

        // Block the visitor at the station walls.
        ctx.addCollider({STATION.x - STATION_WIDTH * 0.5f, 0.0f, STATION.z - STATION_DEPTH * 0.5f},
                        {STATION.x + STATION_WIDTH * 0.5f, ROOF_Y,
                         STATION.z + STATION_DEPTH * 0.5f});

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
        drawLandscape();
        drawCommandBuilding();
        drawWaterTank();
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