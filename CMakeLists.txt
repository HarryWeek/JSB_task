cmake_minimum_required(VERSION 3.15)
project(MySim)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ------------------- JSBSim -------------------
add_subdirectory(third_party/jsbsim-master)
include_directories(third_party/jsbsim-master/src)

# ------------------- Glad -------------------
add_library(glad "third_party/glad/src/glad.c")
target_include_directories(glad PUBLIC "third_party/glad/include")

# ------------------- ImGui -------------------
set(IMGUI_SOURCES
    third_party/imgui/imgui.cpp
    third_party/imgui/imgui_demo.cpp
    third_party/imgui/imgui_draw.cpp
    third_party/imgui/imgui_tables.cpp
    third_party/imgui/imgui_widgets.cpp
    third_party/imgui/backends/imgui_impl_glfw.cpp
    third_party/imgui/backends/imgui_impl_opengl3.cpp
)
add_library(imgui_lib ${IMGUI_SOURCES})
target_include_directories(imgui_lib PUBLIC
    third_party/imgui
    third_party/imgui/backends
)

# ------------------- GLFW -------------------
set(GLFW_INCLUDE_DIR "third_party/glfw-3.4.bin.WIN64/include")
set(GLFW_LIB_DIR "third_party/glfw-3.4.bin.WIN64/lib-vc2022")

target_include_directories(imgui_lib PUBLIC ${GLFW_INCLUDE_DIR})
target_link_directories(imgui_lib PUBLIC ${GLFW_LIB_DIR})
target_link_libraries(imgui_lib PRIVATE glfw3_mt glfw3)

# ------------------- ImPlot -------------------
add_library(implot_lib
    third_party/implot/implot.cpp
    third_party/implot/implot_items.cpp
)
target_include_directories(implot_lib PUBLIC third_party/implot)
target_link_libraries(implot_lib PUBLIC imgui_lib)

# ------------------- 可执行文件 -------------------
set(SRC_CORE
    src/core/SimpleAircraftSim.h
    src/core/SimpleAircraftSim.cpp
    src/core/SimulationEngine.h
    src/core/SimulationEngine.cpp
    src/core/PropertyAccessor.h
    src/core/PropertyAccessor.cpp
    src/core/FlightState.h
    src/core/ISimulator.h
)

set(SRC_SCRIPT
    src/script/SimpleFlightScript.h
    src/script/SimpleFlightScript.cpp
)



add_executable(task2
    src/main/task2.cpp
    ${SRC_CORE}
    ${SRC_SCRIPT}
)

add_executable(task3
    src/main/task3.cpp
    ${SRC_CORE}
    src/failure/EngineThrustDegradation.h
    src/failure/EngineThrustDegradation.cpp
    ${SRC_SCRIPT}
)

add_executable(task4
    src/main/task4.cpp
    ${SRC_CORE}
    ${SRC_SCRIPT}
)

# ------------------- GUI -------------------
add_library(gui_lib
    src/gui/GuiManager.cpp
    src/gui/GuiRenderer.cpp
)

target_include_directories(gui_lib PUBLIC "${CMAKE_SOURCE_DIR}/src")
target_link_libraries(gui_lib PUBLIC imgui_lib implot_lib glfw3_mt)

# ------------------- 链接库 -------------------
set(COMMON_LIBS
    libJSBSim
    imgui_lib
    implot_lib
    glad
    opengl32
    gui_lib
)

target_link_libraries(task2 PRIVATE ${COMMON_LIBS})
target_link_libraries(task3 PRIVATE ${COMMON_LIBS})
target_link_libraries(task4 PRIVATE ${COMMON_LIBS})