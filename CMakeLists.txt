cmake_minimum_required(VERSION 3.10)
project(envhdrs LANGUAGES C CXX)

# -- Build target --
add_library(envhdrs INTERFACE)

# -- Include directories --
target_include_directories(envhdrs INTERFACE include)

# -- Install headers --
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/include")
    install(
        DIRECTORY "${CMAKE_CURRENT_LIST_DIR}/include/"
        DESTINATION include
        FILES_MATCHING
            PATTERN "*.h"
            PATTERN "*.hpp"
            PATTERN "*.hh"
            PATTERN "*.hxx"
            PATTERN "*.inl"
    )
endif()
