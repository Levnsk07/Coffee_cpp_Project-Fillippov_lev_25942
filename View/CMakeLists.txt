
add_library(ViewLib STATIC I_View.h)
target_include_directories(ViewLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

message(STATUS "Starting Build ViewLib")

#add_subdirectory(Console_View)
add_subdirectory(wxWidgets)
#add_subdirectory(Gui_Ray)


#add_library(ViewLib INTERFACE)
#target_include_directories(ViewLib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
#target_link_libraries(ViewLib INTERFACE active_view)

message(STATUS "Done Build ViewLib")
