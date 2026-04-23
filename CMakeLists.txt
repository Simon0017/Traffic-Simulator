cmake_minimum_required(VERSION 3.21)

project(
    "traffic_sim"
    VERSION 0.0.0
    LANGUAGES CXX
)

add_executable(traffic_sim
                src/main.cpp
                src/net_models.cpp
                src/utils.cpp
                src/traffic_simulation.cpp
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


find_package(fmt CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

target_link_libraries(traffic_sim
    PRIVATE
        fmt::fmt
        nlohmann_json::nlohmann_json
)

target_include_directories(traffic_sim
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)