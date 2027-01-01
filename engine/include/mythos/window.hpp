#pragma once

#include <SDL3/SDL.h>

#include <cstdint>
#include <memory>

namespace mythos {

// A window with an SDL renderer. Owns its reference to the SDL video subsystem.
class Window {
public:
    // Returns nullptr on failure; SDL_GetError() describes why.
    [[nodiscard]] static std::unique_ptr<Window> create(const char* title, int width, int height);

    ~Window();
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    // Clears to an opaque colour and presents the frame.
    [[nodiscard]] bool clear(std::uint8_t r, std::uint8_t g, std::uint8_t b);

private:
    Window() = default;

    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
};

// True for a window-close or quit request, or when Escape is pressed.
[[nodiscard]] bool is_quit_event(const SDL_Event& event);

// Reads "--frames N" (exit after N frames, used by smoke tests). Returns 0 for no limit.
[[nodiscard]] int frame_limit(int argc, const char* const* argv);

}  // namespace mythos
