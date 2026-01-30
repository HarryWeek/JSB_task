## Task 1 Build and Run JSBSim (Baseline)

Requirements:
1. Successfully build JSBSim (Debug or Release)
2. Use an existing aircraft model (e.g. 737)
3. Run a simulation for 60 seconds

Answer:

Example command line:

> JSBSim.exe --root=C:\Dpan\codes\C++\JSBsim\jsbsim-master\jsbsim-master --script=C:\Dpan\codes\C++\JSBsim\jsbsim-master\jsbsim-master\scripts\737_cruise.xml --realtime --end=60

I used the 737 for verification and collected simulation output (see pics/task1.png).

---

## Task 2: Read and Output Flight States

__Requirements: __

During the simulation loop, dynamic show the output on GUI (Windows App or OpenGL App)  the following values at each step:

* Simulation time (s)  

* Altitude (m or ft) 

* True Airspeed (TAS)  

* Pitch angle  

* Roll angle 

__Technical Constraints: __

* Data must be retrieved via JSBSim public interfaces
* Direct access to private members or hardcoded values is not allowed

__Evaluation Focus:__

* Understanding of FGFDMExec
* Proper use of the PropertyManager

__Answer:__

I chose the C172X for the simulation. Please refer to the **task2.cpp** file for the complete code.

The implementation results are shown in the figure below:

![task2](pics/task2.png)

* I implemented a small runtime that reads flight state from JSBSim via its public PropertyManager and renders values + time-series plots with ImGui/ImPlot.
* Main integration points:
  * src/main/task2.cpp — initializes the wrapper, flight script and GUI, runs the simulation loop and pushes FlightState into the plotting buffer.
  * src/core/SimpleAircraftSim.* — thin simulator wrapper used by the rest of the application.
  * src/core/PropertyAccessor.* — queries JSBSim properties with FGFDMExecGetPropertyManager() and SGPropertyNodegetValue to construct a FlightState.
  * src/gui/FlightDataBuffer.h — stores time-windowed vectors for plotting.
  * src/gui/GuiRenderer.* and src/gui/GuiManager.* — render numeric fields and plots.
* Values shown (per frame): simulation time, altitude, true airspeed, pitch, roll. These are read from the following JSBSim property nodes in PropertyAccessor:
  * simulation/sim-time-sec
  * position/h-sl-meters
  * velocities/vtrue-fps
  * attitude/pitch-rad
  * attitude/roll-rad
* Data access strictly uses the JSBSim public interface (PropertyManager and SetPropertyValue); no private fields or hardcoded internals are used.
* Core loop behavior: sim.step(dt) → script.update(sim) → state = sim.getFlightState() → dataBuffer.push(state, windowSeconds) → GUI render.

## Task 3: Implement a Simple Failure Model (Core Task)

__Failure Definition: Engine Thrust Degradation __

__Failure Logic:__

* Failure triggers at t = 20 s
* Maximum engine thrust decreases linearly 
* Over 5 seconds, thrust is reduced to 50% 
* After that, thrust remains constant 

__Implementation Approach (free choice, but must be justified): __

* Using JSBSim properties 
* By extending without modifying a JSBSim module 
* By externally controlling thrust input

__Output Requirements: __

* Show thrust values before, during, and after the failure
* Aircraft state changes should be observable 

__Evaluation Focus:__

* Understanding that simulation systems are more than if-else 
* Respect for existing architecture 

__Answer:__

I implemented EngineThrustDegradation as an external failure module that linearly modifies a JSBSim engine property to reduce thrust over time.

The implementation results are shown in the figure below:

![task3](pics/task3.png)

* Key files:
  * src/failure/EngineThrustDegradation.h/.cpp — computes currentEfficiency_ from configured start / end times and applies it via ISimulator.
  * src/failure/FailureModel.h — abstract failure interface used by the application.
  * src/main/task3.cpp — constructs the failure module, calls update(state.time) and apply(sim) each loop, and records thrust for plotting.
  * src/core/SimpleAircraftSim.* and src/core/PropertyAccessor.* — set the actual JSBSim property used by the failure model.

* Mechanism:
  * The failure changes the JSBSim property "propulsion/engine/volumetric-efficiency" through ISimulator::setVolumetricEfficiency (SimpleAircraftSim implements ISimulator).
  * EngineThrustDegradation::update(simTime) computes a linear interpolation between initial and final efficiencies between start and end times; apply(sim) writes the value to the simulator.
* Configuration and observation:
  * Example configuration in src/main/task3.cpp: FailureStartTime = 20.0, FailureEndTime = 25.0, initial/final efficiencies are configurable (tune to achieve ~50% thrust).
  * Thrust is read from "propulsion/engine/thrust-lbs" and plotted, so you can observe before/during/after failure behavior.
* This approach respects JSBSim architecture: no internal JSBSim source changes, only public property writes.

## Task 4 (Bonus): Simple API Wrapper Design 

__Requirement: __

Design a small C++ wrapper class, for example:

```C++
public: 
    bool init(const std::string& aircraftName); 
    void step(double dt); 
    double getAltitude() const; 
    double getAirspeed() const; 
};
```

* JSBSim internals should be hidden 
* Clean, readable, and maintainable design is expected 

__Evaluation Focus:__

* API design skills 
* Product-level thinking

__Answer:__

* I designed a small, focused wrapper API that hides JSBSim internals and exposes a clean interface for simulation control and state access.
* Key components:
  * src/core/SimpleAircraftSim.h/.cpp — public wrapper with methods:
    * bool init(const stdstring& aircraft_path, const stdstring& root_path);
    * void step(double dt);
    * FlightState getFlightState() const;
    * setters: setThrottle, setMixture, setMagneto, setStarter, setHeadingHold, setAttitudeHold, setAutoTrim;
    * setVolumetricEfficiency(double) — used by failure modules.
    * src/core/SimulationEngine.* — manages FGFDMExec lifecycle, initial conditions and stepping.
    * src/core/PropertyAccessor.* — encapsulates property node lookup and read/write operations.
* Design rationale:
  * Keeps all JSBSim-specific code inside SimulationEngine and PropertyAccessor.
  * Exposes a small, stable API for callers and failure modules to interact with the simulator via ISimulator.
  * Enables easy testing and reuse; failure injection (Task 3) uses the same public API.

The implementation results are shown in the figure below:

![Task4](pics/Task4.png)
