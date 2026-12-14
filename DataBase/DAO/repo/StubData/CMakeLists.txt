add_library(repo_lib STATIC
        Stub_Data.cpp Stub_Data.h
)

target_include_directories(repo_lib PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/../.. # interface
)

target_link_libraries(repo_lib PUBLIC DTO)