#pragma once

#include <memory>
#include <string>

namespace JSBSim { class FGFDMExec; }

/**
 * @brief Thin wrapper around the JSBSim FDM executor.
 *
 * Responsible for initialization of the underlying JSBSim executor and
 * advancing the simulation. The implementation details are hidden in Impl.
 */
class SimulationEngine {
public:
    SimulationEngine();
    ~SimulationEngine();

    /**
     * @brief Initialize the underlying FDM with the given aircraft and root paths.
     *
     * @param aircraft_path Path to aircraft configuration.
     * @param root_path Root data path for JSBSim resources.
     * @return true on success, false otherwise.
     */
    bool init(const std::string& aircraft_path, const std::string& root_path);

    /**
     * @brief Advance the simulation by dt seconds.
     *
     * @param dt Time step in seconds.
     */
    void step(double dt);

    JSBSim::FGFDMExec& getExec();

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};