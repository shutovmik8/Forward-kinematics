cmake_minimum_required(VERSION 3.17)
project(forward_kinematics LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

add_executable(forward_kinematics
        src/main.cpp
        src/qt_main_window.cpp
        src/forward_kinematics.cpp
)

target_include_directories(forward_kinematics PRIVATE src)
target_link_libraries(forward_kinematics PRIVATE Qt6::Widgets)
