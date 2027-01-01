// Smallest example of input handling: Space toggles the clear colour.
#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL_main.h>

#include <memory>

#include "mythos/window.hpp"

namespace {

struct App {
    std::unique_ptr<mythos::Window> window;
    int frames_left = 0;  // 0 means run until asked to quit
    bool alternate = false;
};

}  // namespace

SDL_AppResult SDL_AppInit(void** appstate, int argc, char** argv) {
    auto app = std::make_unique<App>();
    app->frames_left = mythos::frame_limit(argc, argv);
    app->window = mythos::Window::create("Mythos: clear colour (press Space)", 1280, 720);
    if (!app->window) {
        SDL_Log("Startup failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    *appstate = app.release();
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
    if (event->type == SDL_EVENT_KEY_DOWN && event->key.key == SDLK_SPACE && !event->key.repeat) {
        auto& app = *static_cast<App*>(appstate);
        app.alternate = !app.alternate;
    }
    return mythos::is_quit_event(*event) ? SDL_APP_SUCCESS : SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
    auto& app = *static_cast<App*>(appstate);
    if (!app.window->clear(app.alternate ? 120 : 24, 26, app.alternate ? 32 : 96)) {
        SDL_Log("Frame failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    if (app.frames_left > 0 && --app.frames_left == 0) {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult /*result*/) {
    // SDL calls SDL_Quit() after this returns.
    delete static_cast<App*>(appstate);
}
