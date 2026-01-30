#include "SimpleFlightScript.h"
#include "../core/SimpleAircraftSim.h"

class SimpleFlightScript::Impl {
public:
	bool engine_started = false;
	bool trim_set = false;
	bool altitude_hold_enable = false;
	double engine_start_time = 0;
	double trim_time = 0;
	double altitude_hold_time = 0;
	double throttle = 0;
	double mixture = 0;
	double magneto = 0;
};

SimpleFlightScript::SimpleFlightScript()
	: impl_(std::make_unique<Impl>()) {}

SimpleFlightScript::~SimpleFlightScript() = default;

/**
 * @brief Update the script state and apply scheduled actions.
 *
 * @param sim Reference to the SimpleAircraftSim instance to control.
 */
void SimpleFlightScript::update(SimpleAircraftSim& sim) {
	double current_time = sim.getFlightState().time;

	// Handle engine start
	if (!impl_->engine_started && current_time >= impl_->engine_start_time) {
		applyEngineStart(sim);
	}

	// Handle trim
	if (!impl_->trim_set && current_time >= impl_->trim_time) {
		applyTrim(sim);
	}

	// Handle altitude hold
	if (!impl_->altitude_hold_enable && current_time >= impl_->altitude_hold_time) {
		applyAltitudeHold(sim);
	}
}

void SimpleFlightScript::applyEngineStart(SimpleAircraftSim& sim) {
	sim.setThrottle(impl_->throttle);
	sim.setMixture(impl_->mixture);
	sim.setMagneto(impl_->magneto);
	sim.setStarter(true);
	sim.setHeadingHold(false);
	impl_->engine_started = true;
}

void SimpleFlightScript::applyTrim(SimpleAircraftSim& sim) {
	sim.setAutoTrim(false);
	impl_->trim_set = true;
}

void SimpleFlightScript::applyAltitudeHold(SimpleAircraftSim& sim) {
	sim.setAttitudeHold(true);
	impl_->altitude_hold_enable = true;
}

void SimpleFlightScript::configEngineStart(double time, double thr, double mix, double mag) {
	impl_->engine_start_time = time;
	impl_->throttle = thr;
	impl_->mixture = mix;
	impl_->magneto = mag;
}

void SimpleFlightScript::configureTrim(double time) {
	impl_->trim_time = time;
}

void SimpleFlightScript::configureAltitudeHold(double time) {
	impl_->altitude_hold_time = time;
}

