#include "SimulationEngine.h"

#include <FGFDMExec.h>
#include <initialization/FGInitialCondition.h>
#include <simgear/props/props.hxx>


class SimulationEngine::Impl {
public:
    JSBSim::FGFDMExec FDMExec;

    bool init(const std::string& aircraft_path, const std::string& root_path) {
        FDMExec.SetRootDir(SGPath(root_path));
        FDMExec.SetAircraftPath(SGPath("aircraft"));
        FDMExec.SetEnginePath(SGPath("engine"));
        FDMExec.SetSystemsPath(SGPath("systems"));

        if (!FDMExec.LoadModel(aircraft_path)) {
            return false;
        }

        auto IC = FDMExec.GetIC();
        if(!IC) {
            return false;
		}

        if (!IC->Load(SGPath("reset01"))) {
            return false;
        }

        FDMExec.RunIC();

        return true;
    }

    void step(double dt) {
        FDMExec.Setdt(dt);
        FDMExec.Run();
    }
};

SimulationEngine::SimulationEngine() : impl_(std::make_unique<Impl>()) {}
SimulationEngine::~SimulationEngine() = default;

/**
 * @brief Initialize the simulation engine.
 *
 * @param aircraft_path Path to the aircraft model.
 * @param root_path Path to the JSBSim root directory.
 * @return true on successful initialization.
 */
bool SimulationEngine::init(const std::string& aircraft_path, const std::string& root_path) {
    return impl_->init(aircraft_path, root_path);
}

void SimulationEngine::step(double dt) {
    impl_->step(dt);
}

JSBSim::FGFDMExec& SimulationEngine::getExec() {
    return impl_->FDMExec;
}