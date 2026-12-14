

find_package(SQLite3)


add_library(repo_lib STATIC
        Repo_SQL.cpp Repo_SQL.h
)

target_include_directories(repo_lib PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/../.. # interface
)

target_link_libraries(repo_lib PUBLIC DTO)
target_link_libraries(repo_lib PRIVATE SQLite3::SQLite3)

