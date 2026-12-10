
# skull - ReXGlue Recompiled Project
#
# This file is yours to edit. 'rexglue migrate' will NOT overwrite it.
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
project(skull LANGUAGES CXX)

if(APPLE)
    enable_language(OBJC OBJCXX)
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(rexglue 0.13.1 REQUIRED CONFIG)
rexglue_project(skull OUTPUT_DIR generated)

# Sources
set(SKULL_SOURCES
    src/main.cpp
    src/common/misc.cpp
    src/raskulls_achievement_hook.cpp
)

if(WIN32)
    add_executable(skull WIN32 ${SKULL_SOURCES})
else()
    add_executable(skull ${SKULL_SOURCES})
endif()

# Windows application icon
if(WIN32)
    enable_language(RC)
    target_sources(skull PRIVATE resources/raskulls.rc)
endif()

rexglue_setup_target(skull)

add_custom_command(TARGET skull POST_BUILD
    COMMAND ${CMAKE_COMMAND}
        "-DSOURCE=${CMAKE_CURRENT_SOURCE_DIR}/skull.toml"
        "-DDEST=$<TARGET_FILE_DIR:skull>/skull.toml"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/CopyDefaultConfig.cmake"
    COMMENT "Initializing player configuration"
    VERBATIM
)

# Copy the base-game verification hash alongside skull.exe.
add_custom_command(TARGET skull POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/expected_xex.sha256"
        "$<TARGET_FILE_DIR:skull>/expected_xex.sha256"
    COMMENT "Copying expected XEX hash"
    VERBATIM
)