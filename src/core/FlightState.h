#pragma once

/**
 * @brief Snapshot of basic flight parameters used by the simulator and UI.
 *
 * Fields represent common physical/state values. Units are indicated in the
 * member comments.
 */
struct FlightState {
	double altitude = 0.0;  // meters
	double airspeed = 0.0;  // fps
	double pitch = 0.0;     // rad
	double roll = 0.0;		// rad
	double time = 0.0;		//seconds
	double thrust = 0.0;	//lbs
};