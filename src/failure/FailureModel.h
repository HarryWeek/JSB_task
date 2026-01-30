#pragma once

class ISimulator;


/**
 * @brief Abstract base class for simulation failure models.
 *
 * A FailureModel represents a time-varying fault or degradation that can be
 * applied to an ISimulator. Implementations are expected to:
 *  - update(simulationTime): update internal state for the given simulation time
 *    (e.g. compute current severity or interpolated value).
 *  - apply(sim): apply the current failure effect to the provided simulator
 *    (e.g. modify simulator parameters such as volumetric efficiency).
 *
 * Typical usage in the simulation loop:
 *  1. call update(currentTime) to compute the current failure state;
 *  2. call apply(simulator) to propagate the effect into the simulator.
 */
class FailureModel {
public:
	virtual ~FailureModel() = default;

	virtual void update(double simulationTime) = 0;

	
	virtual void apply(ISimulator &sim) = 0;
};
