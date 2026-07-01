add_executable(cave_tests
    test_smoke.cpp
)

target_link_libraries(cave_tests PRIVATE cave_engine)
target_include_directories(cave_tests PRIVATE ${PROJECT_SOURCE_DIR}/include)

add_test(NAME smoke COMMAND cave_tests)
