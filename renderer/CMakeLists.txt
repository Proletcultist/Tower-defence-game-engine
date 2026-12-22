add_library(renderer STATIC)

target_sources(renderer
    PRIVATE
        src/renderer.cpp
)

target_include_directories(renderer
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(renderer
    PUBLIC
        raylib
)