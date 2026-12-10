cmake_minimum_required(VERSION 3.14)
project(RostelekomTask LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets Sql)

add_executable(RostelekomTask
    main.cpp
    mainwindow.h mainwindow.cpp
    graphics.h graphics.cpp
    database.h database.cpp
    shapecountdelegate.h shapecountdelegate.cpp
)

target_link_libraries(RostelekomTask PRIVATE Qt5::Widgets Qt5::Sql)
