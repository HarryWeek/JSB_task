#pragma once

#include <memory>
#include <string>
#include "FlightState.h"
#include "ISimulator.h"

class SimulationEngine;
class PropertyAccessor;


/**
 * @brief High-level, simplified aircraft simulator used by the application.
 *
 * Wraps a SimulationEngine and PropertyAccessor to provide a smaller API for
 * the UI and tasks. Implements ISimulator so failure models can modify
 * internal simulator parameters (e.g. volumetric efficiency).
 */
class SimpleAircraftSim : public ISimulator {
public:
    SimpleAircraftSim();
    ~SimpleAircraftSim();

    /**
     * @brief Initialize simulation with aircraft and root paths.
     *
     * @param aircraft_path Path to aircraft configuration.
     * @param root_path Root data path for resources.
     * @return true on success.
     */
    bool init(const std::string& aircraft_path, const std::string& root_path);

    /**
     * @brief Advance simulation by dt seconds.
     *
     * @param dt Time step in seconds.
     */
    void step(double dt);

    /**
     * @brief Get a snapshot of the current flight state.
     *
     * Returns a FlightState struct with commonly used values for UI and logic.
     */
    FlightState getFlightState() const;

    void setThrottle(double value);
    void setMixture(double value);
    void setMagneto(int value);
    void setStarter(int value);
    void setHeadingHold(bool on);
    void setAttitudeHold(bool on);
    void setAutoTrim(bool on);
	
    double getVolumetricEfficiency();

    void setVolumetricEfficiency(double value) override;

private:
    std::unique_ptr<SimulationEngine> engine_;
    std::unique_ptr<PropertyAccessor> props_;
};