cmake_minimum_required(VERSION 3.20)
project(packingtape VERSION 0.0.1.0)

include(FetchContent)

FetchContent_Declare(
    tomlplusplus
    GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
    GIT_TAG v3.4.0
)
FetchContent_MakeAvailable(tomlplusplus)

add_executable(packing_tape main.cpp)
target_link_libraries(packing_tape tomlplusplus::tomlplusplus)
set_target_properties(packing_tape PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED TRUE
    OUTPUT_NAME packt
)
