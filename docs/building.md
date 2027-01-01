# Building and testing

## Requirements

- CMake 3.25+
- A C++20 compiler: Visual Studio 2022+, GCC 13+, or a recent Clang / Xcode
- Network access on the first configure (SDL and GoogleTest are downloaded and hash-checked)
- WebAssembly only: Emscripten 4.0.9 (the CI version) and Ninja

Linux also needs SDL's development headers. The `apt-get install` list in
[ci.yml](../.github/workflows/ci.yml) is the reference for Ubuntu 24.04.

## Native (Windows, Linux, macOS)

```sh
cmake --preset native
cmake --build --preset native --parallel
ctest --preset native
```

Executables are in `build/native/bin/` (`build/native/bin/Debug/` with Visual Studio).
Run `mythos_sandbox`; close the window or press Escape to quit. `--frames N` exits after N frames.

The `ci` preset is the same build with warnings as errors.

For a release build with single-configuration generators (Make, Ninja):

```sh
cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --parallel
```

With Visual Studio or Xcode, add `--config Release` to the build command instead.

## WebAssembly

Install and activate the SDK (this sets `EMSDK`, which the preset uses):

```sh
git clone https://github.com/emscripten-core/emsdk
cd emsdk
./emsdk install 4.0.9
./emsdk activate 4.0.9
source ./emsdk_env.sh        # Windows: emsdk_env.bat
```

Then, from the repository root:

```sh
cmake --preset web
cmake --build --preset web --parallel
python3 -m http.server --directory build/web/bin 8000
```

Open <http://localhost:8000/mythos_sandbox.html>. Browsers will not load `.wasm` from `file://`.
Unit tests are native only.

## Formatting

```sh
git ls-files '*.cpp' '*.hpp' | xargs pipx run clang-format==23.1.8 -i
```
