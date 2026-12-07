cmake_minimum_required(VERSION 3.10)
set (CMAKE_CXX_STANDARD 20)
add_compile_definitions(MIKU_PEEK_VERSION="0.0.0")

project(miku)

include_directories("Headers")

set(PRECOMPILED_HEADER "Headers/pch.hpp")
set(SOURCES
    "Sources/main.cpp"
    "Sources/App.cpp"

    "Sources/Core/CPUData.cpp"
    "Sources/Core/DiskData.cpp"
    "Sources/Core/GPUData.cpp"
    "Sources/Core/NetworkData.cpp"
    "Sources/Core/RAMData.cpp"
    "Sources/Core/TerminalData.cpp"

    "Sources/RenderUtility/Color.cpp"
    "Sources/RenderUtility/LogoRender.cpp"
    "Sources/RenderUtility/UserInterface.cpp"
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_precompile_headers(${PROJECT_NAME} PRIVATE ${PRECOMPILED_HEADER})