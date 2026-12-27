#include <gtest/gtest.h>

import numera.geometry.triangle_meshes;

using namespace numera;

TEST(GeometryTriangleMeshes, Initialization) {
    // Just verify the placeholder module runs cleanly
    EXPECT_NO_THROW(geometry::test_geometry_triangle_meshes());
}
