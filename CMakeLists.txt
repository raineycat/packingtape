cmake_minimum_required(VERSION 3.20)
project(packingtape VERSION 0.0.1.0)

set(BUILD_SHARED_LIBS FALSE)

add_subdirectory(tomlplusplus)
add_subdirectory(minizip-ng)

add_executable(packing_tape main.cpp rule.cpp zip.cpp)
target_link_libraries(packing_tape tomlplusplus::tomlplusplus minizip)
set_target_properties(packing_tape PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED TRUE
    OUTPUT_NAME packt
)
