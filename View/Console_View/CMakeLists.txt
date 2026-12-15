
target_sources(ViewLib PRIVATE
    Console_view.cpp
    Console_view.h
)
message(STATUS "Starting Build Console View")





#add_library(active_view STATIC
#        Console_view.cpp
#        Console_view.h
#)
#
#target_include_directories(active_view PUBLIC
#        ${CMAKE_CURRENT_SOURCE_DIR}
#        ${CMAKE_CURRENT_SOURCE_DIR}/..
#)

target_link_libraries(ViewLib PUBLIC DTO)
target_link_libraries(ViewLib PUBLIC Service)


message(STATUS "DONE Build Console View")
