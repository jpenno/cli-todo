# C++23 Starter

A small, reusable C++23 project template using **devenv**, **CMake**, **Ninja**, **Catch2 v3**, and Clang sanitizers.

## Requirements

- Nix with flakes enabled
- devenv

## Get started

```bash
devenv shell
configure
build
test
./build/cpp23_starter
```

Expected output:

```text
Hello, C++23!
```

## Run sanitizers

```bash
configure-asan
test-asan
```

This creates a separate `build-asan` directory with AddressSanitizer and UndefinedBehaviorSanitizer enabled.

## Useful commands

The same tasks are available through `just`:

```bash
just configure
just build
just test
just configure-asan
just test-asan
just format
just clean
```

Or use the devenv scripts (`configure`, `build`, `test`, and so on) directly inside `devenv shell`.

## Project layout

```text
.
├── devenv.nix
├── CMakeLists.txt
├── include/
│   └── cpp23_starter/
│       └── greeting.hpp
├── src/
│   ├── greeting.cpp
│   └── main.cpp
└── tests/
    └── test_greeting.cpp
```

- Put public headers under `include/`.
- Put implementation files and `main.cpp` under `src/`.
- Put unit tests under `tests/`.
- Keep application logic in the library target so it can be tested independently of `main()`.

## Compiler warnings

The project enables `-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion`.

To make warnings fail the build, configure with:

```bash
cmake -S . -B build -G Ninja \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_COMPILER=clang++ \
  -DMY_PROJECT_WARNINGS_AS_ERRORS=ON
```

## Notes

- Catch2 is supplied by Nix (`catch2_3`) and discovered by CMake with `find_package`.
- `devenv.lock` is generated when you initialise/lock your devenv project. Commit it to pin your environment.
- If you change compilers or sanitizer options, use a fresh build directory or remove the existing one. CMake caches compiler selection.
