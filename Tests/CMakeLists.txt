enable_testing()

add_executable(valenne_tests
    EngineInitializationTests.cpp
)

target_link_libraries(valenne_tests PRIVATE valenne_core)
add_test(NAME engine_initialization COMMAND valenne_tests)
