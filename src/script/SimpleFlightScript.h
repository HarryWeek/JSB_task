#pragma once

#include<cstring>
#include<memory>
#include<string>
class SimpleAircraftSim;

/**
 * @brief Small scripted controller that schedules simple aircraft actions.
 *
 * SimpleFlightScript provides a lightweight, time-based scripting API used
 * in tests and demo tasks. It schedules and applies high-level actions
 * (engine start, trim, altitude hold) to a SimpleAircraftSim instance. The
 * implementation details are hidden behind a PImpl type.
 */
class SimpleFlightScript {
public:
	/**
	 * @brief Construct a new SimpleFlightScript instance.
	 *
	 * Initializes internal state; no simulator is referenced until update()
	 * or configuration methods are called.
	 */
	SimpleFlightScript();

	/**
	 * @brief Destroy the SimpleFlightScript instance.
	 */
	~SimpleFlightScript();

	/**
	 * @brief Called periodically to execute scheduled actions.
	 *
	 * This method should be invoked from the simulation loop. The script
	 * compares the internal schedule with the simulator time and applies
	 * configured inputs when their scheduled time is reached.
	 *
	 * @param sim Reference to the SimpleAircraftSim instance to control.
	 */
	void update(SimpleAircraftSim& sim);
	
	/**
	 * @brief Immediately apply the configured engine-start inputs to the simulator.
	 *
	 * This helper applies the previously configured engine-start settings
	 * (throttle, mixture, magneto) to the provided SimpleAircraftSim instance.
	 * Used by update() when the scheduled engine-start time has been reached,
	 * or can be invoked directly to force the sequence.
	 *
	 * @param sim Simulator instance to receive the engine-start inputs.
	 */
	void applyEngineStart(SimpleAircraftSim& sim);

	/**
	 * @brief Apply the configured trim action to the simulator.
	 *
	 * When invoked, this function enables or triggers the auto-trim behavior
	 * on the simulator according to the script's configuration. Called by
	 * update() at the scheduled trim time or can be used to manually invoke trim.
	 *
	 * @param sim Simulator instance on which to perform the trim action.
	 */
	void applyTrim(SimpleAircraftSim& sim);

	/**
	 * @brief Enable or apply altitude-hold behavior on the simulator.
	 *
	 * This function toggles or configures altitude-hold on the provided
	 * SimpleAircraftSim (if supported). Typically called by update() when the
	 * configured time is reached to activate altitude hold automatically.
	 *
	 * @param sim Simulator instance to configure for altitude hold.
	 */
	void applyAltitudeHold(SimpleAircraftSim& sim);

	/**
	 * @brief Schedule an engine start event.
	 *
	 * At the given time (seconds) the script will set throttle, mixture and
	 * magneto values on the simulator to emulate an engine start sequence.
	 *
	 * @param time Time in seconds when to apply the settings.
	 * @param thr Throttle setting (unitless, simulator-specific range).
	 * @param mix Mixture setting (unitless).
	 * @param mag Magneto setting (integer index).
	 */
	void configEngineStart(double time, double thr, double mix, double mag);

	/**
	 * @brief Schedule an auto-trim action at a specific time.
	 *
	 * When the scheduled time is reached the script will enable/configure
	 * trimming behaviour on the simulator.
	 *
	 * @param time Time in seconds when to perform the trim action.
	 */
	void configureTrim(double time);

	/**
	 * @brief Schedule an altitude-hold activation.
	 *
	 * At the specified time the script will enable altitude hold on the
	 * simulator (if supported by SimpleAircraftSim).
	 *
	 * @param time Time in seconds when to enable altitude hold.
	 */
	void configureAltitudeHold(double time);
private:
	class Impl;
	std::unique_ptr<Impl> impl_;
};

