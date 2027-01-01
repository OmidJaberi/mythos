# Pinned source archives, verified by hash. To upgrade, change URL and URL_HASH together.
include(FetchContent)

# Archives are kept outside the build tree so rebuilds and CI can reuse them.
set(MYTHOS_DOWNLOAD_DIR "${PROJECT_SOURCE_DIR}/.deps" CACHE PATH "Dependency archive cache")

# SDL is linked statically, so there are no shared libraries to copy next to executables.
set(SDL_SHARED OFF CACHE BOOL "")
set(SDL_STATIC ON CACHE BOOL "")
set(SDL_TEST_LIBRARY OFF CACHE BOOL "")

FetchContent_Declare(
  SDL3
  URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-3.4.22.tar.gz
  URL_HASH SHA256=60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427
  DOWNLOAD_DIR "${MYTHOS_DOWNLOAD_DIR}"
  SYSTEM
)
FetchContent_MakeAvailable(SDL3)

if(MYTHOS_BUILD_TESTS AND NOT EMSCRIPTEN)
  # Match the dynamic MSVC runtime that the rest of the build uses.
  set(gtest_force_shared_crt ON CACHE BOOL "")
  set(INSTALL_GTEST OFF CACHE BOOL "")
  set(BUILD_GMOCK OFF CACHE BOOL "")

  FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/releases/download/v1.18.0/googletest-1.18.0.tar.gz
    URL_HASH SHA256=6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5
    DOWNLOAD_DIR "${MYTHOS_DOWNLOAD_DIR}"
    SYSTEM
  )
  FetchContent_MakeAvailable(googletest)
endif()
