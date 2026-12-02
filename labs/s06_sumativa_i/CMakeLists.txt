add_executable(s06_sumativa_i
  Game/main.cpp
  Game/Mapa.cpp
  Game/Obstaculos.cpp
  Game/Personaje.cpp
  Game/Burbuja.cpp
  Game/OrdenUI.cpp
  Game/UI.cpp
  Game/Juego.cpp
)
target_include_directories(s06_sumativa_i PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(s06_sumativa_i PRIVATE course_sdl)
course_warnings(s06_sumativa_i)

file(GLOB_RECURSE S06_ASSETS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/assets/*")
set(S06_ASSETS_STAMP "${CMAKE_CURRENT_BINARY_DIR}/assets.stamp")
add_custom_command(
  OUTPUT "${S06_ASSETS_STAMP}"
  COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/assets"
    "$<TARGET_FILE_DIR:s06_sumativa_i>/assets"
  COMMAND ${CMAKE_COMMAND} -E touch "${S06_ASSETS_STAMP}"
  DEPENDS ${S06_ASSETS}
  COMMENT "Actualizando assets de s06_sumativa_i"
  VERBATIM
)
add_custom_target(s06_sumativa_i_assets DEPENDS "${S06_ASSETS_STAMP}")
add_dependencies(s06_sumativa_i s06_sumativa_i_assets)
