{ pkgs, ... }:

{
  packages = with pkgs; [
    clang
    clang-tools
    gcc
    cmake
    ninja
    catch2_3
    gdb
    lldb
    just
  ];

  env.CMAKE_EXPORT_COMPILE_COMMANDS = "ON";

  scripts.configure.exec = ''
    cmake -S . -B build -G Ninja \
      -DCMAKE_BUILD_TYPE=Debug \
      -DCMAKE_CXX_COMPILER=clang++
  '';

  scripts.configure-release.exec = ''
    cmake -S . -B build-release -G Ninja \
      -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_CXX_COMPILER=clang++
  '';

  scripts.build-release.exec = ''
    cmake --build build-release --parallel
  '';

  scripts.test-release.exec = ''
    ctest --test-dir build-release --output-on-failure
  '';

  scripts.build.exec = ''
    cmake --build build
  '';

  scripts.run-test.exec = ''
    cmake --build build
    ctest --test-dir build --output-on-failure
  '';

  scripts.configure-asan.exec = ''
    cmake -S . -B build-asan -G Ninja \
      -DCMAKE_BUILD_TYPE=Debug \
      -DCMAKE_CXX_COMPILER=clang++ \
      -DMY_PROJECT_ENABLE_SANITIZERS=ON
  '';

  scripts.test-asan.exec = ''
    cmake --build build-asan &&
    ctest --test-dir build-asan --output-on-failure
  '';

  scripts.format.exec = ''
    find src include tests -type f \( -name '*.cpp' -o -name '*.hpp' \) \
      -print0 | xargs -0 -r clang-format -i
  '';

  scripts.run.exec = ''
      build
    ./build/cpp23_starter
  '';

  enterShell = ''
    printf '\033[H\033[2J'
    echo "C++23 starter environment ready"
    echo "Clang: $(clang++ --version | head -n 1)"
    echo "CMake: $(cmake --version | head -n 1)"
  '';
}
