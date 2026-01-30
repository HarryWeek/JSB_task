#pragma once

#include <vector>
#include <algorithm>
#include "../core/FlightState.h"


/**
 * @brief Circular-like buffer holding recent flight parameter time series.
 *
 * FlightDataBuffer stores parallel vectors of scalar flight values (time,
 * altitude, airspeed, pitch, roll, thrust). The push() method appends a new
 * FlightState and then trims old samples older than the specified window.
 *
 * Note: This container assumes appended FlightState.time values are
 * non-decreasing (monotonic). trimOldData uses lower_bound on the time vector
 * to find the cutoff index and erases older prefix elements from all vectors.
 */
struct FlightDataBuffer {
    std::vector<double> time;
    std::vector<double> altitude;
    std::vector<double> airspeed;
    std::vector<double> pitch;
    std::vector<double> roll;
    std::vector<double> thrust;

    /**
     * @brief Append a new sample and discard data older than windowSeconds.
     *
     * @param state FlightState snapshot to append.
     * @param windowSeconds Time window (seconds) to keep; older samples are removed.
     */
    void push(const FlightState& state, double windowSeconds) {
        time.push_back(state.time);
        altitude.push_back(state.altitude);
        airspeed.push_back(state.airspeed);
        pitch.push_back(state.pitch);
        roll.push_back(state.roll);
        thrust.push_back(state.thrust);

        trimOldData(windowSeconds);
    }

private:

    /**
     * @brief Remove samples older than (latest_time - windowSeconds).
     *
     * Uses std::lower_bound on the time vector to find the first element
     * that is within the window and erases the prefix from all stored vectors.
     *
     * @param windowSeconds Time range to retain (seconds).
     */
    void trimOldData(double windowSeconds) {
        if (time.empty()) return;
        double cutoff = time.back() - windowSeconds;
        auto it = std::lower_bound(time.begin(), time.end(), cutoff);
        size_t index = std::distance(time.begin(), it);

        if (it != time.begin()) {
            time.erase(time.begin(), it);
            altitude.erase(altitude.begin(), altitude.begin() + index);
            airspeed.erase(airspeed.begin(), airspeed.begin() + index);
            pitch.erase(pitch.begin(), pitch.begin() + index);
            roll.erase(roll.begin(), roll.begin() + index);
            thrust.erase(thrust.begin(), thrust.begin() + index);
        }
    }
};