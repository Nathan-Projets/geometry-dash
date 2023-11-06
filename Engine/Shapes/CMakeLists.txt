add_library(
	EShape
    circle.cpp
    rectangle.cpp
)

target_include_directories(EShape PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(EShape PUBLIC Engine glad glfw glm stb freetype ${IRRKLANG_LIBRARY})
