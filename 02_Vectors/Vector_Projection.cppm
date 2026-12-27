export module numera.vectors.projection;

import numera.vectors.basics;
import numera.vectors.dot_product;
import numera.util;


export namespace numera::vectors {

    [[nodiscard]]
    float scalarProj ( const vector3 a, const vector3 b ) {

        const float magB = magnitude(b);
        if (util::floatEqual(magB, 0.0f))
            return 0.0f;

        return dot(a, b) / magB;
    }

    [[nodiscard]]
    vector3 vecProj ( const vector3 a, const vector3 b ) {
        const float magB = magnitude(b);
        if (util::floatEqual(magB, 0.0f))
            return {0.0f, 0.0f, 0.0f};

        const float sProj = scalarProj(a, b);
        return b * (sProj / magB);
    }

    [[nodiscard]]
    vector3 vecRej ( const vector3 a, const vector3 b) {
        return a - vecProj(a, b);
    }


}
