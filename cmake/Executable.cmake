# Common setup for runnable programs on every platform.
function(mythos_add_executable target)
  add_executable(${target} ${ARGN})
  target_link_libraries(${target} PRIVATE mythos::engine)
  mythos_set_warnings(${target})
  if(EMSCRIPTEN)
    # Emits <target>.html, <target>.js and <target>.wasm.
    set_target_properties(${target} PROPERTIES SUFFIX ".html")
  endif()
endfunction()
