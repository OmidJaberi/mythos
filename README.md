# Mythos Engine

Foundation for a general-purpose real-time engine in C++20. At this stage it opens a window,
processes input, clears the screen and shuts down cleanly, natively and in the browser.

```sh
cmake --preset native
cmake --build --preset native --parallel
ctest --preset native
```

- [Building and testing](docs/building.md)
- [Design decisions](docs/design.md)

| Path | Contents |
| --- | --- |
| `engine/` | Static library `mythos::engine` |
| `apps/sandbox/` | Main executable (native and WebAssembly) |
| `examples/clear_color/` | Minimal input example |
| `tests/` | GoogleTest unit tests and CTest smoke tests |
| `cmake/` | Dependencies, warnings, executable setup |
