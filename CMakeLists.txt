cmake_minimum_required(VERSION 3.15)
project(cgame LANGUAGES C)

find_package(PkgConfig REQUIRED)
pkg_check_modules(NCURSES REQUIRED ncursesw)

file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)
add_executable(${PROJECT_NAME} ${SRC_FILES})

target_include_directories(${PROJECT_NAME} 
    PRIVATE include
    PRIVATE ${NCURSES_INCLUDE_DIRS}
)

target_link_directories(${PROJECT_NAME} 
    PRIVATE ${NCURSES_LIBRARY_DIRS}
)

target_link_libraries(${PROJECT_NAME} 
    PRIVATE ${NCURSES_LIBRARIES}
)
