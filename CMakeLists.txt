cmake_minimum_required(VERSION 3.16)
project(FacultyCourseProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

add_executable(FacultyCourseProject
    main.cpp
    Student.h
    Discipline.h
    Auth.h
    Auth.cpp
    FacultySystem.h
    FacultySystem.cpp
    LoginDialog.h
    LoginDialog.cpp
    AddStudentDialog.h
    AddStudentDialog.cpp
    PopularityChartWidget.h
    PopularityChartWidget.cpp
    MainWindow.h
    MainWindow.cpp
)

target_link_libraries(FacultyCourseProject PRIVATE Qt6::Widgets Qt6::Sql)
