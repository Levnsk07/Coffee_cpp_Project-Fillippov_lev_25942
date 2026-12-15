cmake_minimum_required(VERSION 3.16)
project(playGround LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

message(STATUS "START Build wxWidgets->View")

include(FetchContent)

# Отключаем лишние цели wxWidgets для ускорения сборки
set(wxBUILD_SHARED OFF CACHE BOOL "" FORCE)
set(wxBUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(wxBUILD_TESTS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        wxWidgets
        GIT_REPOSITORY  https://github.com/wxWidgets/wxWidgets.git
        GIT_TAG        v3.2.6
        GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(wxWidgets)

target_sources(ViewLib PRIVATE
        Wx_view.cpp
        Wx_view.h
)

target_link_libraries(ViewLib PRIVATE wx::core wx::base)
target_link_libraries(ViewLib PUBLIC DTO)
target_link_libraries(ViewLib PUBLIC Service)

message(STATUS "DONE Build wxWidgets->View")
