cmake_minimum_required(VERSION 3.14)
project(imgui_test)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable OpenMP for parallel physics calculations
find_package(OpenMP REQUIRED)

include(FetchContent)

# Fetch GLFW
FetchContent_Declare(
  glfw
  GIT_REPOSITORY https://github.com/glfw/glfw
  GIT_TAG        3.3.8
)
FetchContent_MakeAvailable(glfw)

# Fetch ImGui
FetchContent_Declare(
  imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui
  GIT_TAG        docking
)
FetchContent_MakeAvailable(imgui)

# Create the executable
add_executable(imgui_test src/main.cpp src/pixel_canvas.cpp src/bodies.cpp src/physics.cpp)

# Link GLFW and OpenMP
target_link_libraries(imgui_test PRIVATE glfw OpenMP::OpenMP_CXX)

# Include ImGui directories
target_include_directories(imgui_test PRIVATE 
    ${imgui_SOURCE_DIR} 
    ${imgui_SOURCE_DIR}/backends
)

# Compile ImGui sources
target_sources(imgui_test PRIVATE
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

# Link OpenGL (system specific)
if(WIN32)
    target_link_libraries(imgui_test PRIVATE opengl32)
elseif(APPLE)
    target_link_libraries(imgui_test PRIVATE "-framework OpenGL" "-framework Cocoa" "-framework IOKit" "-framework CoreVideo")
else()
    target_link_libraries(imgui_test PRIVATE GL)
endif()
