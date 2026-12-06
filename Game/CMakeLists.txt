add_executable(valenne
    Main.cpp
    Save/SaveSystem.cpp
)

target_link_libraries(valenne PRIVATE valenne_core)
