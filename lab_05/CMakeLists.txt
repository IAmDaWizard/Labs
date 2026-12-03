add_library(lab_05_lib src/Flight.cpp
        src/BST.cpp
        src/Criteria.cpp
        src/Container.cpp)

add_executable(lab_05 src/main.cpp)

add_executable(lab_05_tests
        tests/test.cpp
)

target_link_libraries(lab_05_tests PRIVATE
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(lab_05_tests)
