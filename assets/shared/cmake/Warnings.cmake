# Warning level used by every generated target.
# Call pigeon_warnings(your_target) after add_executable / add_library.

function(pigeon_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /permissive-)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
  endif()
endfunction()
