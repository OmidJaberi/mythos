# Design decisions

- **SDL main callbacks** (`SDL_AppInit/Event/Iterate/Quit`) instead of a `while` loop. SDL drives
  the loop on desktop and uses Emscripten's main loop in the browser, so the applications need
  no platform `#ifdef`s. The same entry model is the one SDL recommends for mobile.
- **A very small engine library.** `Window` handles SDL video setup and teardown; two free functions
  cover quit events and the smoke-test argument. SDL types are used directly, not wrapped.
- **SDL_Renderer only to clear the screen.** It is a placeholder, not a rendering architecture.
- **FetchContent with pinned, hashed archives.** No package manager to install. The cost is that SDL
  is compiled from source in each new build tree.
- **Static SDL.** No runtime libraries to copy next to executables.
- **Warnings per target.** Mythos code gets strict warnings; dependency headers are `SYSTEM`.
  Warnings are errors in CI and optional locally.
- **Headless tests.** Tests use SDL's dummy video driver and software renderer. They check startup,
  frames and shutdown, but not a real display.

Not yet covered: iOS and Android packaging, install rules and a licence.
