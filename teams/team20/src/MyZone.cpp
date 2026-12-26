// team20 - Fire Station

#include <citylab/CityLab.h>

#include <vector>

#include "Sprinkler.h"
#include "Animated.h"
#include "StationMotion.h"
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
#include "TruckOnPath.h"
#include "LadderMotion.h"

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

        ctx.addCollider({COMMAND.x - CMD_WIDTH * 0.5f, 0.0f, COMMAND.z - CMD_DEPTH * 0.5f}, 
                        {COMMAND.x + CMD_WIDTH * 0.5f, CMD_ROOF_Y, COMMAND.z + CMD_DEPTH * 0.5f});
        ctx.addCollider({TANK.x - TANK_COLLIDER_R, 0.0f, TANK.z - TANK_COLLIDER_R},
                        {TANK.x + TANK_COLLIDER_R, TANK_TOP, TANK.z + TANK_COLLIDER_R});

        ctx.log("hello from " + ctx.teamId() + " on plot " + ctx.plot().id);

        motions_.push_back(&officeDoor_);
        motions_.push_back(&bayDoors_);
        motions_.push_back(&commandDoor_);
        motions_.push_back(&sprinkler_);
        motions_.push_back(&truck_);
    }

    void update(const Frame& frame) override {
        for (Animated* motion : motions_) motion->update(frame);
    }

    void draw(const Context&) const override {
        glCallList(scenery_);
        for (const Animated* motion : motions_) motion->draw();
    }

    void reset() override {
        for (Animated* motion : motions_) motion->reset();
    }

    void onKey(int key) override {
        for (Animated* motion : motions_) motion->onKey(key);
    }

private:
    // The layout is designed for a plot of at least
    // 2*PLOT_HALF_X by 2*PLOT_HALF_Z.
    void checkPlotFits(Context& ctx) const {
        const PlotInfo& plot = ctx.plot();

        if (plot.width < 2.0f * PLOT_HALF_X ||
            plot.depth < 2.0f * PLOT_HALF_Z) {
            ctx.log("WARNING: plot " + plot.id +
                    " is smaller than the layout assumes");
        }
    }

    void drawScenery(const PlotInfo& plot) const {
        drawGround(plot);
        drawStation();
        drawLandscape();
        drawCommandBuilding();
        drawWaterTank();
        drawTower();
        drawFirefighterTrainingArea();
        drawHydrants();
        drawTrees(plot);
        drawStreetLamps();
    }

    GLuint scenery_ = 0;
    OfficeDoorMotion officeDoor_;
    BayDoorMotion bayDoors_;
    Sprinkler sprinkler_;
    CommandDoorMotion commandDoor_;
    std::vector<Animated*> motions_;
    TruckOnPath truck_;
};

}  // namespace team20

CITYLAB_REGISTER_ZONE(team20::MyZone);
