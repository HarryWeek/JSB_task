#include "SimpleAircraftSim.h"
#include "SimulationEngine.h"
#include "PropertyAccessor.h"

namespace PropertyPaths {
    constexpr const char* THROTTLE = "fcs/throttle-cmd-norm";
    constexpr const char* MIXTURE = "fcs/mixture-cmd-norm";
	constexpr const char* MAGNETO = "propulsion/magneto_cmd";
    constexpr const char* STARTER = "propulsion/starter_cmd";
    constexpr const char* HEADING_HOLD = "ap/heading_hold";
    constexpr const char* ATTITUDE_HOLD = "ap/attitude_hold";
    constexpr const char* AUTO_TRIM = "simulation/do_simple_trim";
	constexpr const char* VOLUMETRIC_EFFICIENCY = "propulsion/engine/volumetric-efficiency";
}

SimpleAircraftSim::SimpleAircraftSim()
    : engine_(std::make_unique<SimulationEngine>()),
    props_(std::make_unique<PropertyAccessor>()) {
}

SimpleAircraftSim::~SimpleAircraftSim() = default;

bool SimpleAircraftSim::init(const std::string& aircraft_path, const std::string& root_path) {
    if (!engine_->init(aircraft_path, root_path)) {
        return false;
    }
    
    return props_->init(engine_->getExec());
}

void SimpleAircraftSim::step(double dt) {
    engine_->step(dt);
}

FlightState SimpleAircraftSim::getFlightState() const {
    return props_->getFlightState();
}

void SimpleAircraftSim::setThrottle(double value) {
    props_->setPropertyValue(PropertyPaths::THROTTLE, value);
}

void SimpleAircraftSim::setMixture(double value) {
    props_->setPropertyValue(PropertyPaths::MIXTURE, value);
}

void SimpleAircraftSim::setMagneto(int value) {
    props_->setPropertyValue(PropertyPaths::MAGNETO, value);
}

void SimpleAircraftSim::setStarter(int value) {
    props_->setPropertyValue(PropertyPaths::STARTER, value);
}

void SimpleAircraftSim::setHeadingHold(bool on) {
    props_->setPropertyValue(PropertyPaths::HEADING_HOLD, on ? 1 : 0);
}

void SimpleAircraftSim::setAttitudeHold(bool on) {
    props_->setPropertyValue(PropertyPaths::ATTITUDE_HOLD, on ? 1 : 0);
}

void SimpleAircraftSim::setAutoTrim(bool on) {
    props_->setPropertyValue(PropertyPaths::AUTO_TRIM, on ? 1 : 0);
}

void SimpleAircraftSim::setVolumetricEfficiency(double value)  {
    props_->setPropertyValue(PropertyPaths::VOLUMETRIC_EFFICIENCY, value);
}

double SimpleAircraftSim::getVolumetricEfficiency() {
	return props_->getPropertyValue(PropertyPaths::VOLUMETRIC_EFFICIENCY);
}