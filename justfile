# Configure a Debug build using Clang
configure:
    cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=clang++

# Build the project
build:
    cmake --build build

# Run unit tests
test:
    ctest --test-dir build --output-on-failure

# Configure and run with AddressSanitizer and UBSan
configure-asan:
    cmake -S . -B build-asan -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=clang++ -DMY_PROJECT_ENABLE_SANITIZERS=ON

test-asan: 
    cmake --build build-asan
    ctest --test-dir build-asan --output-on-failure

# Format C++ source files
format:
    find src include tests -type f \\( -name '*.cpp' -o -name '*.hpp' \\) -print0 | xargs -0 -r clang-format -i

# Remove generated build directories
clean:
    rm -rf build build-asan
