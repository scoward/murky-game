cmake_minimum_required(VERSION 3.20)
project(murky_game LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
set(FETCHCONTENT_QUIET FALSE)
option(FETCHCONTENT_UPDATES_DISCONNECTED "Reuse downloaded dependencies without checking their remotes" ON)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_PROGRESS TRUE
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(raylib)

add_executable(murky_game src/main.cpp)
target_link_libraries(murky_game PRIVATE raylib)

# Keep the executable launchable through CMake on every platform. Using the
# target file generator expression handles Windows' .exe suffix and the
# configuration subdirectories used by multi-config generators such as VS.
add_custom_target(run
    COMMAND $<TARGET_FILE:murky_game>
    DEPENDS murky_game
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    USES_TERMINAL)

if(APPLE)
    target_link_libraries(murky_game PRIVATE "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
elseif(UNIX)
    target_link_libraries(murky_game PRIVATE m pthread dl rt X11)
endif()
