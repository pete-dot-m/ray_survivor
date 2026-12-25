function(add_game_test name)
  add_executable(test_${name} test_${name}.c)

  target_link_libraries(test_${name} PRIVATE
    "${PROJECT_NAME}_core"
  )

  add_test(
    NAME ${name}
    COMMAND test_${name}
  )
endfunction()

add_game_test(actor)

