

add_library(DAO STATIC
        DAO.h
        DAO.cpp
)

add_subdirectory(repo/StubData)
#add_subdirectory(repo/SQL_repo)

target_include_directories(DAO PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(DAO
        PUBLIC DTO
        PRIVATE repo_lib
)
