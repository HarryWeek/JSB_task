#include "PropertyAccessor.h"

#include <FGFDMExec.h>
#include <simgear/props/props.hxx>


class PropertyAccessor::Impl {
public:
    JSBSim::FGFDMExec* fdm = nullptr;

    SGPropertyNode* timeNode = nullptr;
    SGPropertyNode* altNode = nullptr;
    SGPropertyNode* airspeedNode = nullptr;
    SGPropertyNode* pitchNode = nullptr;
    SGPropertyNode* rollNode = nullptr;
    SGPropertyNode* thrustNode = nullptr;

    bool init(JSBSim::FGFDMExec& f) {
        fdm = &f;
        auto pm = fdm->GetPropertyManager();
        if (!pm) return false;

        timeNode = pm->GetNode("simulation/sim-time-sec");
        altNode = pm->GetNode("position/h-sl-meters");
        airspeedNode = pm->GetNode("velocities/vtrue-fps");
        pitchNode = pm->GetNode("attitude/pitch-rad");
        rollNode = pm->GetNode("attitude/roll-rad");
        thrustNode = pm->GetNode("propulsion/engine/thrust-lbs");
        return true;
    }

    FlightState getFlightState() const {
        FlightState s{};
        if (timeNode) s.time = timeNode->getValue<double>();
        if (altNode) s.altitude = altNode->getValue<double>();
        if (airspeedNode) s.airspeed = airspeedNode->getValue<double>();
        if (pitchNode) s.pitch = pitchNode->getValue<double>();
        if (rollNode) s.roll = rollNode->getValue<double>();
        if (thrustNode) s.thrust = thrustNode->getValue<double>();
        return s;
    }

    void setPropertyValue(const std::string& name, double value) {
        if (fdm) fdm->SetPropertyValue(name, value);
    }
    void setPropertyValue(const std::string& name, int value) {
        if (fdm) fdm->SetPropertyValue(name, value);
    }
};

PropertyAccessor::PropertyAccessor() : impl_(std::make_unique<Impl>()) {}
PropertyAccessor::~PropertyAccessor() = default;

bool PropertyAccessor::init(JSBSim::FGFDMExec& fdm) {
    return impl_->init(fdm);
}

FlightState PropertyAccessor::getFlightState() const {
    return impl_->getFlightState();
}

void PropertyAccessor::setPropertyValue(const std::string& name, double value) {
    impl_->setPropertyValue(name, value);
}

void PropertyAccessor::setPropertyValue(const std::string& name, int value) {
    impl_->setPropertyValue(name, value);
}


double PropertyAccessor::getPropertyValue(const std::string& name) {
	if (!impl_->fdm) return 0.0;
    return impl_->fdm->GetPropertyValue(name);
}