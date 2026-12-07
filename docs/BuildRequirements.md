# Build Requirements

What the toolchain must provide. The commands to run are in the
[README](../README.md#build).

---

## The toolchain

| | |
| :--- | :--- |
| Language standard | C++23, strict — `CMAKE_CXX_EXTENSIONS OFF` gives `-std=c++23`, not `-std=gnu++23` |
| Required features | C++20 modules (`export module`) and `import std;` |
| Compiler | **GCC 16 or newer** — first release shipping `bits/std.cc` |
| Generator | **Ninja** — Unix Makefiles are unsupported |
| CMake | **4.5 or newer**, enforced by `cmake_minimum_required` |
| Test framework | GoogleTest, fetched automatically by CMake |
| Build types | `Debug`, `Release` |

`import std;` needs no opt-in on CMake 4.5: no `CMAKE_CXX_MODULE_STD`, and no experimental
UUID. Earlier releases gate it behind `CMAKE_EXPERIMENTAL_CXX_IMPORT_STD`, whose value changes
every release — which is why the floor is a hard requirement rather than a recommendation, and
why configuring on an older CMake stops immediately instead of failing later and obscurely.

`CMAKE_EXPORT_COMPILE_COMMANDS` is on, so `compile_commands.json` lands in the build directory.
Editors rely on it to resolve `module` and `import`; without it clangd falls back to plain C++
parsing and reports every module declaration as an unknown type.

### Editors cannot resolve these modules

`compile_commands.json` is necessary but not sufficient. GCC writes binary module interfaces as
`.gcm`; clangd is built on Clang, which reads `.pcm` and cannot parse GCC's format. There is no
module for clangd to find, so `import std;` and every project import report *module not found* —
and because clangd abandons a translation unit at the first failed import, that also costs all
other diagnostics and member completion in the file.

The compiler is the source of truth here; the editor is wrong. Suppressing the one diagnostic in
a `.clangd` file clears the noise but does not restore completion:

```yaml
Diagnostics:
  Suppress: [module_not_found]
```

The real fix needs a clangd built against the same standard library module the build uses, which
means building the project with Clang and libc++ instead.

### Why the compiler version

Module support improves sharply across GCC releases, and the failures are not obvious:

| Version | Behaviour |
| :--- | :--- |
| GCC 13 | Cannot scan module dependencies at all |
| GCC 14 | Scans, but corrupts its own module cache under parallel builds — *"failed to read compiled module cluster"* |
| GCC 15 | Builds modules, but ships no `bits/std.cc`, so `import std;` is unavailable |
| GCC 16+ | Builds this project cleanly, but only serially — see below |

GCC 16 compiling `import std;` is **not parallel-safe**: concurrent jobs produce internal
compiler errors, in a different translation unit each run. That is why every documented build
command passes `-j 1`, and why CI does the same. It is not the GCC 14 module-cache bug under
a new name — this one reproduces on GCC 16 with a clean build directory.

### Targets

| Target | What it is |
| :--- | :--- |
| `EngineNotesLib` | Static library; every `.cppm` module |
| `EngineNotes` | Executable entry point (`main.cpp`) |
| `EngineNotesTests` | GoogleTest suite |

### If configuration fails

C++ modules need a generator that supports **dyndep** — dynamic dependency discovery —
because the compile order cannot be known until module dependencies are scanned. Unix
Makefiles cannot do this, so configuring without `-G Ninja` fails at the generate step:

```
CMake Generate step failed.  Build files cannot be regenerated correctly.
```

The fix is `-G Ninja`.

---

## Compile flags

Applied by CMake:

| Flag | Why |
| :--- | :--- |
| `-std=c++23` | Strict, not `gnu++23` — `CMAKE_CXX_EXTENSIONS` is off |
| `-Wall -Wextra -Wpedantic -mavx` | Set on `EngineNotesLib` (`/W4` on MSVC). Warnings are fixed, never suppressed |
