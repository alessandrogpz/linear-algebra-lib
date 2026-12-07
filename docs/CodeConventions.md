# Code Conventions

Applies to every module and test in this repository.

---

## Standard

C++23, with C++20 modules and `import std;` — see [The standard library](#the-standard-library).

---

## Module structure

One module per concept note. A module interface unit (`.cppm`) has this shape:

```cpp
// Related Concept: [04_Planes](https://github.com/alessandrogpz/computer-graphics-notes/blob/main/01_Mathematics/01_Linear_Algebra/Concepts/05_Geometry/04_Planes.md)
export module geometry_planes;

import std;

import engine_util;

export namespace geometry {
    ...
}
```

| Element | Rule |
| :--- | :--- |
| First line | `// Related Concept:` with an absolute link to the note |
| Standard library | `import std;`, first among the imports |
| Module name | `<topic>_<name>`, lowercase — `geometry_planes`, `vectors_dot_product` |
| Module imports | After `export module`, never inside the fragment |
| Namespace | Per topic — `systems`, `vectors`, `matrices`, `transforms`, `geometry` |

`00_Utils/util.cppm` is the one exception to the first rule: it is a shared utility rather than
the implementation of a concept, so there is no note for it to link.

The notes live in a separate repository, so the link is an absolute URL. A relative path
between repositories resolves in neither GitHub nor Obsidian.

---

## The standard library

`import std;` replaces every standard library `#include`. One line brings in the whole
standard library as a module, so there is no header table to keep in step with the code and
no question of which header a facility lives in.

```cpp
export module geometry_planes;

import std;

import vectors_basics;
```

It goes **first among the imports**, before the project's own modules, and there is no global
module fragment at all — `module;` existed only to hold `#include` directives, so a bare one
left behind is dead syntax.

Plain translation units (`.cpp` — tests, `main.cpp`) use it too. GoogleTest is not part of the
standard library and still arrives by header, with the import after it:

```cpp
#include <gtest/gtest.h>

import std;
```

`import std;` needs **CMake 4.5 or newer** and **GCC 16 or newer** — the first release
shipping `bits/std.cc`, the standard library's own module source. See
[Build requirements](BuildRequirements.md).

---

## Shared utilities

`00_Utils/util.cppm` exports module `engine_util`, namespace `util`. Float comparison
lives there:

```cpp
util::floatEqual(a, b)            // never a == b on floating point
```

`engine_notes.cppm` is the umbrella module and re-exports every sub-module. A new module is
added to it and to `target_sources` in `CMakeLists.txt`.

---

## Stream formatting

`setw`, `setprecision` and `fixed` are sticky on the stream. Save and restore the caller's
formatting around any function that sets them:

```cpp
const std::ios_base::fmtflags savedFlags = std::cout.flags();
const std::streamsize savedPrecision = std::cout.precision();
std::cout << std::fixed << std::setprecision(4);
...
std::cout.flags(savedFlags);
std::cout.precision(savedPrecision);
```

---

## Tests

One test file per module, under `tests/<Topic>/<Name>_tests.cpp`, GoogleTest.

| Assertion | Use |
| :--- | :--- |
| `EXPECT_FLOAT_EQ` | Exact float results |
| `EXPECT_NEAR` | Results carrying accumulated error; state the tolerance |
| `EXPECT_TRUE` / `EXPECT_FALSE` | Predicates |

A module that is still a placeholder gets a placeholder test asserting it runs. Both are
replaced together when the module is implemented.

---

## Compiler warnings

Targets build with `-Wall -Wextra -Wpedantic -mavx`. Warnings are not suppressed; they are
fixed.

---

## See also

* [Build requirements](BuildRequirements.md)
* [Build and run](../README.md#build)
