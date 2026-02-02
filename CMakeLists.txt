cmake_minimum_required(VERSION 3.28)
project(wheelcalc)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt5 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

add_executable(wheelcalc main.cpp
        src/Gui/CalculatorWindow.ui
        src/Gui/CalculatorWindow.cpp
        src/Gui/CalculatorWindow.h
        src/Calculator.cpp
        src/Calculator.h)
set_target_properties(wheelcalc PROPERTIES WIN32_EXECUTABLE ON)
target_link_libraries(wheelcalc
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
)
