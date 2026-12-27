# GoogleTest integration
include(GoogleTest)

# Define test executable containing all unit test files
add_executable(numera_tests
        Systems_of_Equations/Linear_Systems_tests.cpp
        Vectors/Basics_tests.cpp
        Vectors/Coordinate_Systems_tests.cpp
        Vectors/Dot_Product_tests.cpp
        Vectors/Cross_Product_tests.cpp
        Vectors/Vector_Projection_tests.cpp
        Matrices/Basics_tests.cpp
        Matrices/Multiplication_tests.cpp
        Matrices/Determinants_tests.cpp
        Matrices/Inversion_tests.cpp
        Matrices/Orthogonal_tests.cpp
        Matrices/Projection_tests.cpp
        Transforms/Rotations_tests.cpp
        Transforms/Scales_tests.cpp
        Transforms/Reflections_tests.cpp
        Transforms/Skews_tests.cpp
        Transforms/Translations_tests.cpp
        Transforms/Quaternions_tests.cpp
        Geometry/Triangle_Meshes_tests.cpp
        Geometry/Normal_Vectors_tests.cpp
        Geometry/Lines_and_Rays_tests.cpp
)

# Set standards and modules
target_compile_features(numera_tests PRIVATE cxx_std_23)

# Compiler options
if(MSVC)
    target_compile_options(numera_tests PRIVATE /W4)
else()
    target_compile_options(numera_tests PRIVATE -Wall -Wextra -Wpedantic -mavx)
endif()

# Link with our C++ module library and GoogleTest
target_link_libraries(numera_tests
    PRIVATE
        numera
        GTest::gtest_main
)

# Discover tests automatically
gtest_discover_tests(numera_tests)
