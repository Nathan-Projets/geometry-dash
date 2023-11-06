add_library(
	Engine
	resource_manager.cpp
	text_renderer.cpp
	sprite_renderer.cpp
	shader.cpp
	texture.cpp
	utilities.hpp
	camera.hpp
	orthographic_camera.cpp
)

target_include_directories(Engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(Engine PUBLIC glad glfw glm stb freetype ${IRRKLANG_LIBRARY})

add_subdirectory(UI)
add_subdirectory(Shapes)