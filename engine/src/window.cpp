#include "mythos/window.hpp"

#include <charconv>
#include <string_view>

namespace mythos {

std::unique_ptr<Window> Window::create(const char* title, int width, int height) {
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
        return nullptr;
    }
    // From here the destructor releases whatever has been acquired.
    std::unique_ptr<Window> self(new Window());
    if (!SDL_CreateWindowAndRenderer(title, width, height, SDL_WINDOW_RESIZABLE, &self->window_,
                                     &self->renderer_)) {
        return nullptr;
    }
    // Best effort: not every renderer supports vsync.
    SDL_SetRenderVSync(self->renderer_, 1);
    return self;
}

Window::~Window() {
    SDL_DestroyRenderer(renderer_);
    SDL_DestroyWindow(window_);
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

bool Window::clear(std::uint8_t r, std::uint8_t g, std::uint8_t b) {
    return SDL_SetRenderDrawColor(renderer_, r, g, b, SDL_ALPHA_OPAQUE) &&
           SDL_RenderClear(renderer_) && SDL_RenderPresent(renderer_);
}

bool is_quit_event(const SDL_Event& event) {
    return event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED ||
           (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE);
}

int frame_limit(int argc, const char* const* argv) {
    for (int i = 1; i + 1 < argc; ++i) {
        if (std::string_view(argv[i]) == "--frames") {
            const std::string_view value(argv[i + 1]);
            int frames = 0;
            const auto result = std::from_chars(value.data(), value.data() + value.size(), frames);
            const bool whole =
                result.ec == std::errc() && result.ptr == value.data() + value.size();
            return whole && frames > 0 ? frames : 0;
        }
    }
    return 0;
}

}  // namespace mythos
