cmake_minimum_required(VERSION 3.16)
project(ECUGateway LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(ecu_core
    src/Sensor.cpp
    src/VehicleSimulator.cpp
    src/ECUGateway.cpp
    src/ECUControl.cpp
    src/Dashboard.cpp)
target_include_directories(ecu_core PUBLIC include)
target_compile_options(ecu_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(ECUGateway src/main.cpp)
target_link_libraries(ECUGateway PRIVATE ecu_core)