cmake_minimum_required(VERSION 3.12)
project(PostgreSQLApp)

set(CMAKE_CXX_STANDARD 20)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQ REQUIRED libpq)
pkg_check_modules(FMT REQUIRED fmt) 

add_executable(app 
    src/main.cpp
    src/database.cpp
)

target_include_directories(app PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${PQ_INCLUDE_DIRS}
    ${FMT_INCLUDE_DIRS}
)

target_link_libraries(app 
    ${PQ_LIBRARIES}
    ${FMT_LIBRARIES}
)

target_compile_options(app PRIVATE 
    ${PQ_CFLAGS_OTHER}
    ${FMT_CFLAGS_OTHER}
)