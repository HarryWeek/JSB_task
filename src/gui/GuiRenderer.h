#pragma once

#include <GLFW/glfw3.h>
#include "../core/FlightState.h"
#include "FlightDataBuffer.h"

/**
 * @brief Responsible for drawing flight-related UI windows.
 *
 * GuiRenderer exposes methods that render flight state and historical data
 * into immediate-mode UI windows (using the application's chosen GUI library).
 * The implementation is responsible for querying the FlightDataBuffer and
 * formatting values for display.
 */
class GuiRenderer {
public:
    GuiRenderer() = default;
    ~GuiRenderer() = default;

    /**
     * @brief Render a flight information window using the current state and history.
     *
     * @param state Current instantaneous flight state.
     * @param data Historical flight data to display as plots or timelines.
     */
    void RenderFlightWindow(const FlightState& state, const FlightDataBuffer& data);

    /**
     * @brief Render an alternative flight information window using the current state and history.
     *
     * @param state Current instantaneous flight state without thrusts.
     * @param data Historical flight data to display as plots or timelines.
	 */
    void RenderFlightWindow2(const FlightState& state, const FlightDataBuffer& data);
};