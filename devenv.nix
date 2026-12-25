{ pkgs, ... }:

{
  packages = with pkgs; [
    cmake
    ninja
    clang
    clang-tools
    git
    sqlite
    sqlite.dev
    jq
    # Dependencies
    jsoncpp
    util-linux
    zlib
  ];

  # Run `devenv shell` (or `devenv`) at the project root.
  scripts.clean.exec = ''
    rm -rf build
    rm ./*.db
  '';

  scripts.configure.exec = ''
    cmake --preset debug
  '';

  scripts.build.exec = ''
    cmake --build --preset debug
  '';

  scripts.run.exec = ''
    build

    executable=$(cat build/debug/run-path.txt)
    "$executable" "$@"
  '';

  scripts.run-server.exec = ''
    build

    ./build/debug/cli_todo_server
  '';

  scripts.tests.exec = ''
    cmake --build --preset debug
    ./build/debug/cli_todo_tests --reporter console --verbosity high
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

  enterShell = ''
    # clear screen in tmux
    printf '\033[H\033[2J'

    echo "C++23 starter environment ready"
    echo "Clang: $(clang++ --version | head -n 1)"
    echo "CMake: $(cmake --version | head -n 1)"
  '';
}
