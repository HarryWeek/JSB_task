#include "EngineThrustDegradation.h"
#include "../core/ISimulator.h"
#include <algorithm>
#include <stdexcept>
#include <cmath>

#define NDEBUG 1

/*
 * Constructor
 *
 * Validates inputs and initializes currentEfficiency_ to initialEfficiency_.
 * Throws std::invalid_argument if any numeric inputs are not finite or if
 * startTime >= endTime.
 */
EngineThrustDegradation::EngineThrustDegradation(
    double startTime,
    double endTime,
    double initialEfficiency,
    double finalEfficiency)
    : startTime_(startTime),
    endTime_(endTime),
    initialEfficiency_(initialEfficiency),
    finalEfficiency_(finalEfficiency),
    currentEfficiency_(initialEfficiency) {

#ifndef NDEBUG
    // Validate inputs to avoid undefined behavior later.
    if (!std::isfinite(startTime_) || !std::isfinite(endTime_)) {
        throw std::invalid_argument("startTime and endTime must be finite");
    }
    if (startTime_ >= endTime_) {
        throw std::invalid_argument("startTime must be less than endTime");
    }
    if (!std::isfinite(initialEfficiency_) || !std::isfinite(finalEfficiency_)) {
        throw std::invalid_argument("efficiency values must be finite");
    }
#endif
}

/*
 * update
 *
 * Updates currentEfficiency_ based on simulationTime:
 * - If simulationTime is not finite: do nothing.
 * - If simulationTime <= startTime_: currentEfficiency_ = initialEfficiency_.
 * - If simulationTime >= endTime_:   currentEfficiency_ = finalEfficiency_.
 * - Otherwise linearly interpolate between initial and final efficiencies.
 */
void EngineThrustDegradation::update(double simulationTime) {
    if(!std::isfinite(simulationTime)) {
        return;
	}
    if (simulationTime <= startTime_) {
        currentEfficiency_ = initialEfficiency_;
        return;
    }

    if (simulationTime >= endTime_) {
        currentEfficiency_ = finalEfficiency_;
        return;
    }

    const double alpha = (simulationTime - startTime_) / (endTime_ - startTime_);
    currentEfficiency_ = initialEfficiency_ + alpha * (finalEfficiency_ - initialEfficiency_);
}


/*
 * apply
 *
 * Applies the current efficiency to the provided simulator by calling
 * ISimulator::setVolumetricEfficiency(currentEfficiency_).
 */
void EngineThrustDegradation::apply(ISimulator &sim) {
    
    sim.setVolumetricEfficiency(currentEfficiency_);
}
