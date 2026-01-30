#pragma once

#include "FlightState.h"
#include <memory>
#include <string>

namespace JSBSim { class FGFDMExec; }
struct SGPropertyNode;


/**
 * @brief Utility for reading/writing properties on the underlying JSBSim FDM.
 *
 * Encapsulates access to JSBSim properties and converts them to/from
 * FlightState and primitive values. The heavy lifting lives in the Impl type.
 */
class PropertyAccessor {
public:
    PropertyAccessor();
    ~PropertyAccessor();

    /**
     * @brief Initialize accessor with a JSBSim executor instance.
     *
     * @param fdm Reference to an initialized FGFDMExec instance.
     * @return true on successful initialization.
     */
    bool init(JSBSim::FGFDMExec& fdm);

    /**
     * @brief Get a snapshot of the current flight state.
     *
     * Returns a FlightState struct with commonly used values for UI and logic.
	 */
    FlightState getFlightState() const;

    /**
     * @brief Set a property value by name (double overload).
     *
     * @param name Property path/name in JSBSim.
     * @param value Numeric value to set.
     */
    void setPropertyValue(const std::string& name, double value);

    /**
     * @brief Set a property value by name (int overload).
     *
     * @param name Property path/name in JSBSim.
     * @param value Integer value to set.
     */
    void setPropertyValue(const std::string& name, int value);

    /*
     * @brief Read a numeric property value by name.
     *
     * @param name Property path/name in JSBSim.
     * @return The property value as double.
     */
	double getPropertyValue(const std::string& name);

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};