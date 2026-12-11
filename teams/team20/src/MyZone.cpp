// team20 - Fire Station

#include <citylab/CityLab.h>

#include "Ground.h"
#include "Landscape.h"
#include "Layout.h"
#include "Props.h"
#include "Station.h"
#include "Tower.h"
#include "Vehicles.h"

namespace team20 {

using namespace citylab;

class MyZone : public Zone {
public:
    void init(Context& ctx) override {
        checkPlotFits(ctx);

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
<<<<<<< HEAD
    // The layout is designed for a plot of at least 2*PLOT_HALF_X by 2*PLOT_HALF_Z.
    void checkPlotFits(Context& ctx) const {
        const PlotInfo& plot = ctx.plot();
        if (plot.width < 2.0f * PLOT_HALF_X || plot.depth < 2.0f * PLOT_HALF_Z) {
            ctx.log("WARNING: plot " + plot.id + " is smaller than the layout assumes");
        }
    }

    void drawScenery(const PlotInfo& plot) const {
        drawGround(plot);
        drawStation();
        drawTower();
        drawFireTruck();
        drawFirefighterTrainingArea();
        drawHydrants();
        drawTrees(plot);
        drawStreetLamps();
=======
    void drawScenery(const PlotInfo& plot) const {
        drawGround(plot);
        drawStation();
        drawLandscape();
        drawTower();
        drawFireTruck();
        drawSupportVehicle();
        drawFirefighterTrainingArea();
        team20::drawFireHydrant(-14.0f, 5.0f);
        team20::drawFireHydrant(8.0f, 5.0f);
        team20::drawFireHydrant(14.0f, -10.0f);
>>>>>>> 8e4d909d45a0f49473f8daf58547f836afabc6ad
    }

    GLuint scenery_ = 0;
};

}  // namespace team20

CITYLAB_REGISTER_ZONE(team20::MyZone);
