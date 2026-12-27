export module numera.transforms.translations;

import std;

import numera.matrices.basics;
import numera.vectors.basics;

export namespace numera::transforms {
    [[nodiscard]]
    matrices::Matrix4x4 translationMatrix(const vectors::vector3 t)
    {
        matrices::Matrix4x4 T = matrices::Matrix4x4::identity();
        T[0, 3] = t.x;
        T[1, 3] = t.y;
        T[2, 3] = t.z;
        return T;
    }

    [[nodiscard]]
    vectors::vector3 translate(const vectors::vector3 t, const vectors::vector3 v)
    {
        return translationMatrix(t) * v;
    }

    void test_translations() {
        std::cout << "Transforms - Translations Module Initialized" << std::endl;
    }
}
