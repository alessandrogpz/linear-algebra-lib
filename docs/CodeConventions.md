# Code Conventions

Applies to every module and test in this repository.

---

## Standard

C++23, with C++20 modules and `import std;` — see [The standard library](#the-standard-library).

---

## Module structure

One module per concept. A module interface unit (`.cppm`) has this shape:

```cpp
export module numera.geometry.planes;

import std;

import numera.util;

export namespace numera::geometry {
    ...
}
```

| Element | Rule |
| :--- | :--- |
| First line | `export module <name>;` |
| Standard library | `import std;`, first among the imports |
| Module name | `numera.<topic>.<name>`, lowercase — `numera.geometry.planes`, `numera.vectors.dot_product` |
| Module imports | After `export module`, never inside the fragment |
| Namespace | `numera::<topic>` — `systems`, `vectors`, `matrices`, `transforms`, `geometry` |

---

## The standard library

`import std;` replaces every standard library `#include`. One line brings in the whole
standard library as a module, so there is no header table to keep in step with the code and
no question of which header a facility lives in.

```cpp
export module numera.geometry.planes;

import std;

import numera.vectors.basics;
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

`00_Utils/util.cppm` exports module `numera.util`, namespace `numera::util`. Float comparison
lives there:

```cpp
numera::util::floatEqual(a, b)    // never a == b on floating point
```

`numera.cppm` is the umbrella module and re-exports every sub-module. A new module is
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
