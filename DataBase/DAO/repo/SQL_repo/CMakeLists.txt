include(FetchContent)


message("Start Building SQL BD")

find_package(SQLite3 QUIET)
if(NOT SQLite3_FOUND)

    FetchContent_Declare(
            sqlite3_amalgamation
            URL https://www.sqlite.org/2026/sqlite-src-3550000.zip
    )
    FetchContent_MakeAvailable(sqlite3_amalgamation)

    add_library(sqlite3_local STATIC
            ${sqlite3_amalgamation_SOURCE_DIR}/sqlite3.c
            ${sqlite3_amalgamation_SOURCE_DIR}/sqlite3.h
    )
    target_include_directories(sqlite3_local PUBLIC ${sqlite3_amalgamation_SOURCE_DIR})
    add_library(SQLite3::SQLite3 ALIAS sqlite3_local)
endif()

target_sources(DAO PRIVATE
        Repo_SQL.cpp
        Repo_SQL.h
)

target_include_directories(DAO PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/../..
)

target_link_libraries(DAO PUBLIC DTO)
target_link_libraries(DAO PRIVATE SQLite3::SQLite3)
