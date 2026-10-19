add_library(lab02_lib
        src/Constructor.cpp
        src/Rule_of_five_operations.cpp
        src/Basic_methods.cpp
        src/Derivative_integral.cpp
        src/Trim.cpp
        include/Polynomial.h
)

add_executable(TESTS
        tests/polynomial_constructors_test.cpp
        tests/polynomial_assignment_test.cpp
        tests/polynomial_operations_test.cpp
)

target_link_libraries(TESTS PRIVATE lab02_lib GTest::gtest_main)

add_test(NAME PolynomialTests COMMAND TESTS)
