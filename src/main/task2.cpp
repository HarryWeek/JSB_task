#include <FGFDMExec.h>
#include <GLFW/glfw3.h>

#include <memory>

#include "../core/SimpleAircraftSim.h"
#include "../script/SimpleFlightScript.h"

#include "../gui/GuiManager.h"
#include "../gui/GuiRenderer.h"
#include "../gui/FlightDataBuffer.h"

// ====================== Config ======================
namespace Config {
	constexpr int WindowWidth = 1920;           // pixels
	constexpr int WindowHeight = 1080;          // pixels

    constexpr double SimulationRate = 1.0 / 60.0;// seconds
    constexpr double DataWindowSeconds = 30.0;  // seconds

    constexpr const char* DefaultAircraft = "c172x";
    constexpr const char* JSBSimRootPath = "../../../third_party/jsbsim-master";

    constexpr double StartTime = 0.25;          // seconds
    constexpr double ThrottleSetting = 0.65;    // normalized [0.0, 1.0]
    constexpr double MixtureSetting = 0.87;     // normalized [0.0, 1.0]
    constexpr int MagnetoSetting = 3;           // 0: Off, 1: Left, 2: Right, 3: Both
    constexpr double TrimTime = 0.5;            // seconds
    constexpr double AltitudeHoldTime = 5.0;    // seconds
}



// ====================== main ======================
int main() {
    SimpleAircraftSim sim;
    SimpleFlightScript script;
    FlightDataBuffer dataBuffer;
    GuiRenderer renderer;

    if (!sim.init(Config::DefaultAircraft, Config::JSBSimRootPath)) {
        return EXIT_FAILURE;
    }

    script.configEngineStart(
        Config::StartTime, 
        Config::ThrottleSetting, 
        Config::MixtureSetting, 
        Config::MagnetoSetting);
    script.configureTrim(Config::TrimTime);
    script.configureAltitudeHold(Config::AltitudeHoldTime);

    GLFWwindow* window = GuiManager::Init(Config::WindowWidth, Config::WindowHeight, "JSBSim Simulation");
    if (!window) {
        return -1;
    }

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        sim.step(Config::SimulationRate);
        script.update(sim);

        FlightState state = sim.getFlightState();
        dataBuffer.push(state, Config::DataWindowSeconds);

        GuiManager::NewFrame();
        renderer.RenderFlightWindow2(state, dataBuffer);
        GuiManager::RenderAndSwap(window);
    }

    // Cleanup
    GuiManager::Shutdown(window);

    return 0;
}
