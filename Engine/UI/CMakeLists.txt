add_library(
	UIEngine
    ui_element.hpp
    ui_button.cpp
    ui_text.cpp
    ui_canvas.cpp
    ui_renderer.cpp
)

target_include_directories(UIEngine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(UIEngine PUBLIC Engine glad glfw glm stb freetype ${IRRKLANG_LIBRARY})
