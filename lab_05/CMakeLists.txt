add_executable(lab_04 src/main.cpp)

add_executable(lab_04_tests
        tests/Collector_test.cpp
)

target_link_libraries(lab_04_tests PRIVATE
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(lab_04_tests)
