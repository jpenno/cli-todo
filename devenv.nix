{ pkgs, ... }:

{
  packages = with pkgs; [
    cmake
    ninja
    clang
    clang-tools
    git
  ];

  # Run `devenv shell` (or `devenv`) at the project root.
  scripts.configure.exec = ''
    cmake --preset debug
  '';

  scripts.build.exec = ''
    cmake --build --preset debug
  '';

  scripts.run.exec = ''
    build
    ./build/debug/cpp23_starter "$@"
  '';

  scripts.tests.exec = ''
    eco run tests
    cmake --build --preset debug
    ctest --preset debug
    eco finished running tests
  '';

  scripts.configure-asan.exec = ''
    cmake --preset asan
  '';

  scripts.build-asan.exec = ''
    cmake --build --preset asan
  '';

  scripts.test-asan.exec = ''
    cmake --build --preset asan
    ctest --preset asan
  '';

  scripts.configure-release.exec = ''
    cmake --preset release
  '';

  scripts.build-release.exec = ''
    cmake --build --preset release
  '';
}
