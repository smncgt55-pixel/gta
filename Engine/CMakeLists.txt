add_library(valenne_engine INTERFACE)
target_include_directories(valenne_engine INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_library(valenne_core STATIC
    Core/Engine.cpp
)

target_include_directories(valenne_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(valenne_core PUBLIC valenne_engine)
