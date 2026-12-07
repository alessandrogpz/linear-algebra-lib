# Linear Algebra

A C++23 linear algebra library for computer graphics, built with C++20 modules — vectors,
matrices, transforms and the geometry predicates a renderer needs. Every module implements one
concept worked out by hand first; the derivations live in
[linear-algebra-notes](https://github.com/alessandrogpz/linear-algebra-notes), and each
`.cppm` opens with a link to the note it came from.

It is written to be read as much as used. Nothing is a wrapper over a vendor library.

---

## Build

```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j 1
ctest --test-dir build --output-on-failure
```

> [!IMPORTANT]
> **Ninja is required** — C++ modules need dyndep to discover compile order, and Unix
> Makefiles cannot provide it. **GCC 16 or newer** and **CMake 4.5 or newer** are required for
> `import std;`.
>
> **Build serially.** GCC 16 compiling `import std;` races against itself and dies with an
> internal compiler error in a different translation unit each run. `-j 1` is reliable.

Toolchain details in [Build Requirements](docs/BuildRequirements.md).

---

## Layout

| File | Contents |
| :--- | :--- |
| [engine_notes.cppm](engine_notes.cppm) | Umbrella module re-exporting every sub-module |
| [main.cpp](main.cpp) | Scratch entry point for trying a module by hand |
| [CMakeLists.txt](CMakeLists.txt) | Library target and the `FILE_SET CXX_MODULES` list |
| [tests/CMakeLists.txt](tests/CMakeLists.txt) | GoogleTest, one file per module |

### Modules

| Topic | Modules |
| :--- | :--- |
| `00_Utils` | [util](00_Utils/util.cppm) — `util::floatEqual`, never compare floats with `==` |
| `01_Systems_of_Equations` | [Linear_Systems](01_Systems_of_Equations/Linear_Systems.cppm) |
| `02_Vectors` | [Basics](02_Vectors/Basics.cppm) · [Dot_Product](02_Vectors/Dot_Product.cppm) · [Coordinate_Systems](02_Vectors/Coordinate_Systems.cppm) · [Cross_Product](02_Vectors/Cross_Product.cppm) · [Scalar_Triple_Product](02_Vectors/Scalar_Triple_Product.cppm) · [Vector_Projection](02_Vectors/Vector_Projection.cppm) |
| `03_Matrices` | [Basics](03_Matrices/Basics.cppm) · [Matrix_Multiplication](03_Matrices/Matrix_Multiplication.cppm) · [Determinants](03_Matrices/Determinants.cppm) · [Matrix_Inversion](03_Matrices/Matrix_Inversion.cppm) · [Orthogonal_Matrices](03_Matrices/Orthogonal_Matrices.cppm) · [Projection_Matrices](03_Matrices/Projection_Matrices.cppm) |
| `04_Transforms` | [Rotations](04_Transforms/Rotations.cppm) · [Reflections](04_Transforms/Reflections.cppm) · [Scales](04_Transforms/Scales.cppm) · [Skews](04_Transforms/Skews.cppm) · [Translations](04_Transforms/Translations.cppm) · [Quaternions](04_Transforms/Quaternions.cppm) |
| `05_Geometry` | [Triangle_Meshes](05_Geometry/Triangle_Meshes.cppm) · [Normal_Vectors](05_Geometry/Normal_Vectors.cppm) · [Lines_and_Rays](05_Geometry/Lines_and_Rays.cppm) · [Planes](05_Geometry/Planes.cppm) · [Distance_Point_and_Plane](05_Geometry/Distance_Point_and_Plane.cppm) · [Reflection_Through_Plane](05_Geometry/Reflection_Through_Plane.cppm) · [Intersection_Line_and_Plane](05_Geometry/Intersection_Line_and_Plane.cppm) · [Intersection_Three_Planes](05_Geometry/Intersection_Three_Planes.cppm) · [Intersection_Two_Planes](05_Geometry/Intersection_Two_Planes.cppm) · [Transforming_Planes](05_Geometry/Transforming_Planes.cppm) |

Not every module is implemented. Placeholders carry a placeholder test asserting they run, and
both are replaced together when the module is written.

---

## Conventions

Module names are `<topic>_<name>`, lowercase — `geometry_intersection_two_planes`. Each `.cppm`
opens with a `// Related Concept:` link to its note, then `import std;` ahead of the project's
own imports. There is no global module fragment and no `#include` outside the tests, which take
`<gtest/gtest.h>` by header.

A new module is registered in two places: [engine_notes.cppm](engine_notes.cppm) and the
`target_sources` list in [CMakeLists.txt](CMakeLists.txt).

Full rules in [Code Conventions](docs/CodeConventions.md).

---

## The theory

The mathematics is derived in the notes rather than here:
[linear-algebra-notes](https://github.com/alessandrogpz/linear-algebra-notes) indexes every
concept note with the exercises that go with it, and
[computer-graphics-notes](https://github.com/alessandrogpz/computer-graphics-notes) is the
wider knowledge base those notes sit in.
