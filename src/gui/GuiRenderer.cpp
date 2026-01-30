#include "GuiRenderer.h"

#include "imgui.h"
#include "implot.h"
#include <vector>

namespace {
    void renderSinglePlot(const char* title, const char* xLabel, const char* yLabel,
        const std::vector<double>& xData, const std::vector<double>& yData, float plotHeight)
    {
        if (ImPlot::BeginPlot(title, ImVec2(-1, plotHeight))) {
            ImPlot::SetupAxes(xLabel, yLabel, ImPlotAxisFlags_AutoFit, ImPlotAxisFlags_AutoFit);
            if (!xData.empty() && xData.size() == yData.size()) {
                ImPlot::PlotLine(title, xData.data(), yData.data(), static_cast<int>(xData.size()));
            }
            ImPlot::EndPlot();
        }
    }
}

void GuiRenderer::RenderFlightWindow(const FlightState& state, const FlightDataBuffer& data) {
    ImGui::Begin("Flight Data");

    ImGui::Text("Time: %.2f s", state.time);
    ImGui::Text("Altitude: %.2f m", state.altitude);
    ImGui::Text("Airspeed: %.2f fps", state.airspeed);
    ImGui::Text("Pitch: %.2f rad", state.pitch);
    ImGui::Text("Roll: %.2f rad", state.roll);
    ImGui::Text("Thrust: %.2f lbf", state.thrust);

    ImGui::Separator();

    
    constexpr float PlotHeight = 180.0f;
    renderSinglePlot("Altitude", "Time (s)", "Altitude (m)", data.time, data.altitude, PlotHeight);
    renderSinglePlot("True Airspeed", "Time (s)", "Airspeed (fps)", data.time, data.airspeed, PlotHeight);
    renderSinglePlot("Pitch", "Time (s)", "Pitch (rad)", data.time, data.pitch, PlotHeight);
    renderSinglePlot("Roll", "Time (s)", "Roll (rad)", data.time, data.roll, PlotHeight);
    renderSinglePlot("Thrust", "Time (s)", "Thrust (lbf)", data.time, data.thrust, PlotHeight);

    ImGui::End();
}

void GuiRenderer::RenderFlightWindow2(const FlightState& state, const FlightDataBuffer& data) {
    ImGui::Begin("Flight Data");

    ImGui::Text("Time: %.2f s", state.time);
    ImGui::Text("Altitude: %.2f m", state.altitude);
    ImGui::Text("Airspeed: %.2f fps", state.airspeed);
    ImGui::Text("Pitch: %.2f rad", state.pitch);
    ImGui::Text("Roll: %.2f rad", state.roll);
    //ImGui::Text("Thrust: %.2f lbf", state.thrust);

    ImGui::Separator();


    constexpr float PlotHeight = 180.0f;
    renderSinglePlot("Altitude", "Time (s)", "Altitude (m)", data.time, data.altitude, PlotHeight);
    renderSinglePlot("True Airspeed", "Time (s)", "Airspeed (fps)", data.time, data.airspeed, PlotHeight);
    renderSinglePlot("Pitch", "Time (s)", "Pitch (rad)", data.time, data.pitch, PlotHeight);
    renderSinglePlot("Roll", "Time (s)", "Roll (rad)", data.time, data.roll, PlotHeight);
    //renderSinglePlot("Thrust", "Time (s)", "Thrust (lbf)", data.time, data.thrust, PlotHeight);

    ImGui::End();
}