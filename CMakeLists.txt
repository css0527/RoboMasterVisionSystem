cmake_minimum_required(VERSION 3.10)
project(RoboMasterVisionCpp)

set(CMAKE_CXX_STANDARD 14) # Or 17 if preferred
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(OpenCV REQUIRED)
find_package(Threads REQUIRED)
find_package(yaml-cpp REQUIRED) # Assuming yaml-cpp for config loading

# Include directories
include_directories(src)

# Source files
set(SOURCES
    src/main.cpp
    src/core/detector/armor_detector.cpp
    src/core/tracker/roi_predictor.cpp
    src/core/tracker/kalman_tracker.cpp
    src/core/utils/angle_solver.cpp
    src/core/utils/coordinate_transform.cpp
    src/core/utils/config_loader.cpp
    src/core/camera/camera_manager.cpp
    src/hardware/serial_protocol.cpp
    src/pipeline/main_pipeline.cpp
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Link libraries
target_link_libraries(${PROJECT_NAME}
    ${OpenCV_LIBS}
    ${CMAKE_THREAD_LIBS_INIT}
    yaml-cpp
    # Add any other necessary libraries (e.g., serial lib like libserial)
)
