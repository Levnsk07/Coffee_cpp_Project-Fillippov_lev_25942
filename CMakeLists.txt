cmake_minimum_required(VERSION 3.20)
project(Coffee_cpp_Project_V1)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

message(STATUS "Start Building")

add_subdirectory(View)
add_subdirectory(Service)

add_subdirectory(DataBase/DTO)
add_subdirectory(DataBase/DAO)

add_executable(Coffee_cpp_Project_V1
        main.cpp
)

target_link_libraries(Coffee_cpp_Project_V1 PRIVATE
        ViewLib DTO Service
)

target_link_libraries(ViewLib INTERFACE DTO)
target_link_libraries(Service PUBLIC DTO)
target_link_libraries(Service PUBLIC DAO)
