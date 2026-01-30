#pragma once
#include "FailureModel.h"

/**
 * @brief Failure model that linearly degrades engine thrust (volumetric efficiency).
 *
 * This failure model modifies the simulator's volumetric efficiency from
 * initialEfficiency to finalEfficiency over the interval [startTime, endTime].
 * Before startTime the efficiency remains at initialEfficiency, after endTime
 * it remains at finalEfficiency. The class stores the current interpolated
 * efficiency and exposes update/apply methods used by the simulation loop.
 */
class EngineThrustDegradation final : public FailureModel {
public:
     /**
     * @brief Construct a new EngineThrustDegradation failure model.
     *
     * @param startTime Time (seconds) when degradation starts. Must be finite and less than endTime.
     * @param endTime Time (seconds) when degradation finishes. Must be finite and greater than startTime.
     * @param initialEfficiency Volumetric efficiency before startTime.
     * @param finalEfficiency Volumetric efficiency after endTime.
     *
     * @throws std::invalid_argument if times or efficiencies are not finite or if startTime >= endTime.
     */
    EngineThrustDegradation(double startTime,
        double endTime,
        double initialEfficiency,
        double finalEfficiency);

    /**
     * @brief Update internal state for the given simulation time.
     *
     * Computes currentEfficiency_ by linearly interpolating between
     * initialEfficiency_ and finalEfficiency_ when simulationTime is within
     * (startTime_, endTime_). If simulationTime is outside the interval, sets
     * currentEfficiency_ to the corresponding endpoint value.
     *
     * @param simulationTime Current simulation time in seconds.
     */
    void update(double simulationTime) override;

    /**
     * @brief Apply the current failure effect to the simulator.
     *
     * Calls ISimulator::setVolumetricEfficiency with the current efficiency
     * computed by update().
     *
     * @param sim Simulator to modify.
     */
    void apply(ISimulator &sim) override;

private:
    double startTime_;
    double endTime_;

    double initialEfficiency_;
    double finalEfficiency_;

    double currentEfficiency_;
};
