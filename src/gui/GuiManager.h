#pragma once

#include <GLFW/glfw3.h>

/**
 * @brief Helper class that wraps GLFW/context lifecycle and frame handling.
 *
 * GuiManager provides static convenience functions to initialize the window
 * and GUI context, begin a new frame, render and swap buffers, and shut down
 * resources when the application exits.
 */
class GuiManager {
public:
    
    /**
     * @brief Initialize GLFW/window and GUI context.
     *
     * @param width Window width in pixels.
     * @param height Window height in pixels.
     * @param title Window title.
     * @return Pointer to created GLFWwindow, or nullptr on failure.
     */
    static GLFWwindow* Init(int width, int height, const char* title);

    /**
     * @brief Prepare GUI for a new frame (input handling, new-frame calls).
     */
    static void NewFrame();

    /**
     * @brief Render the UI and present the back buffer.
     *
     * @param window GLFW window whose buffers should be swapped.
     */
    static void RenderAndSwap(GLFWwindow* window);

    /**
     * @brief Shutdown GUI and destroy the window/context.
     *
     * @param window GLFW window to destroy (may be nullptr).
     */
    static void Shutdown(GLFWwindow* window);
};