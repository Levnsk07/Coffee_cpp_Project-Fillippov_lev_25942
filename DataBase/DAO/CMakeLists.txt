
#add_library(DAO STATIC I_DataBase.h)


add_library(DAO STATIC DAO.h)
target_include_directories(DAO PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}
)

message(STATUS "Starting Build DAO")

target_link_libraries(DAO PUBLIC DTO)



#add_subdirectory(repo/StubData)
add_subdirectory(repo/SQL_repo)


#add_library(DAO INTERFACE)
#target_include_directories(DAO INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
#target_link_libraries(DAO INTERFACE repo_lib)

message(STATUS "Done Build DAO")






#add_library(DAO STATIC
#        DAO.h
#        DAO.cpp
#)
#
#add_subdirectory(repo/StubData)
##add_subdirectory(repo/SQL_repo)
#
#target_include_directories(DAO PUBLIC
#        ${CMAKE_CURRENT_SOURCE_DIR}
#        ${CMAKE_CURRENT_SOURCE_DIR}/..
#)
#
#target_link_libraries(DAO
#        PUBLIC DTO
#        PRIVATE repo_lib
#)
#
#add_library(DAO STATIC
#        DAO.cpp
#        DAO.h
#        I_DataBase.h
#)
#
#target_include_directories(DAO PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
#
#target_link_libraries(DAO PUBLIC DTO)
#
#add_subdirectory(repo/SQL_repo)
#target_link_libraries(DAO PRIVATE SQL_repo)
#
#add_subdirectory(repo/StubData)
#target_link_libraries(DAO PRIVATE StubData)
