cmake_minimum_required(VERSION 3.16)

project(TestTask LANGUAGES CXX)

enable_testing()

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Test)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Test)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(TestDummyTask tst_testdummytask.cpp
                        ../dummytask.cpp
                        ../backuptask.cpp
                        ../scheduledtime.cpp)

add_executable(TestRobocopyTask ../backuptask.cpp
                        ../scheduledtime.cpp
                        ../robocopytask.cpp
                        tst_testrobocopytask.cpp)


add_test(NAME TestDummyTask COMMAND TestDummyTask)
add_test(NAME TestRobocopyTask COMMAND TestRobocopyTask)

target_link_libraries(TestDummyTask PRIVATE Qt${QT_VERSION_MAJOR}::Test)
target_link_libraries(TestRobocopyTask PRIVATE Qt${QT_VERSION_MAJOR}::Test)

