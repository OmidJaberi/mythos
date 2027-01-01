#include "mythos/window.hpp"

#include <gtest/gtest.h>

TEST(Window, CreatesClearsAndShutsDownHeadless) {
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "software");
    {
        const auto window = mythos::Window::create("test", 64, 64);
        ASSERT_NE(window, nullptr) << SDL_GetError();
        EXPECT_TRUE(window->clear(0, 0, 0)) << SDL_GetError();
    }
    EXPECT_EQ(SDL_WasInit(SDL_INIT_VIDEO), 0U);
    SDL_Quit();
}

TEST(Events, RecognisesQuitRequests) {
    SDL_Event event{};
    event.type = SDL_EVENT_QUIT;
    EXPECT_TRUE(mythos::is_quit_event(event));

    event.type = SDL_EVENT_KEY_DOWN;
    event.key.key = SDLK_ESCAPE;
    EXPECT_TRUE(mythos::is_quit_event(event));

    event.key.key = SDLK_SPACE;
    EXPECT_FALSE(mythos::is_quit_event(event));
}

TEST(Arguments, ReadsFrameLimit) {
    const char* valid[] = {"app", "--frames", "3"};
    const char* invalid[] = {"app", "--frames", "3x"};
    EXPECT_EQ(mythos::frame_limit(3, valid), 3);
    EXPECT_EQ(mythos::frame_limit(3, invalid), 0);
    EXPECT_EQ(mythos::frame_limit(1, valid), 0);
}
