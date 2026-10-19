add_library(lab02_lib
        src/Constructor.cpp
        include/Polynomial.h
        src/Rule_of_five_operations.cpp
        src/Basic_methods.cpp
        src/Derivative_integral.cpp
        src/Trim.cpp
)

target_include_directories(lab02_lib PUBLIC include)
