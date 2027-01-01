include(GoogleTest)

add_executable(mythos_tests window_test.cpp)
target_link_libraries(mythos_tests PRIVATE mythos::engine GTest::gtest_main)
mythos_set_warnings(mythos_tests)
gtest_discover_tests(mythos_tests DISCOVERY_MODE PRE_TEST)

# Smoke tests: each program starts, renders a few frames and exits cleanly, headless.
set(programs mythos_sandbox)
if(TARGET mythos_example_clear_color)
  list(APPEND programs mythos_example_clear_color)
endif()
foreach(program IN LISTS programs)
  add_test(NAME smoke.${program} COMMAND ${program} --frames 3)
  set_tests_properties(smoke.${program} PROPERTIES
    ENVIRONMENT "SDL_VIDEO_DRIVER=dummy;SDL_RENDER_DRIVER=software"
    TIMEOUT 30)
endforeach()
