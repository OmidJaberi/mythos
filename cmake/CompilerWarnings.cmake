# Applied per target, so third-party code keeps its own warning settings.
function(mythos_set_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /permissive-)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
  endif()
  set_property(TARGET ${target} PROPERTY COMPILE_WARNING_AS_ERROR ${MYTHOS_WARNINGS_AS_ERRORS})
endfunction()
