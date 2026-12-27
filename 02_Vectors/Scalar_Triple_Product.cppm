export module numera.vectors.scalar_triple_product;

import numera.vectors.basics;
import numera.vectors.dot_product;
import numera.vectors.cross_product;

export namespace numera::vectors {

    [[nodiscard]]
    float tripleScalarProd ( const vector3 a, const vector3 b, const vector3 c) {

        return dot(c,crossProd(a, b));
    }
}
