export module numera.vectors.dot_product;

import std;

import numera.vectors.basics;
import numera.util;

export namespace numera::vectors {

    [[nodiscard]]
    float dot(const vector3 a, const vector3 b) {
        return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
    }

    [[nodiscard]]
    float dot(const vector4 a, const vector4 b) {
        return (a.x * b.x) + (a.y * b.y) + (a.z * b.z) + (a.w * b.w);
    }

    [[nodiscard]]
    float dotGeo(const vector3 a, const vector3 b, const float theta) {
        return magnitude(a) * magnitude(b) * std::cos(theta);
    }

    [[nodiscard]]
    float angle(const vector3 a, const vector3 b)
    {
        const float magA = magnitude(a);
        const float magB = magnitude(b);
        if (util::floatEqual(magA, 0.0f) || util::floatEqual(magB, 0.0f)) return 0.0f;

        const float cosTheta = dot(a, b) / (magA * magB);

        // Prevent floating-point precision issues from pushing cosTheta outside [-1.0, 1.0]
        const float clampedCosTheta = std::clamp(cosTheta, -1.0f, 1.0f);
        return std::acos(clampedCosTheta);
    }
}
