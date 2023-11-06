set(APP_ICON_RESOURCE_WINDOWS "${CMAKE_BINARY_DIR}/Resources/Textures/logo.ico")
configure_file("${CMAKE_CURRENT_SOURCE_DIR}/logo.rc.in" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/logo.rc")

if (WIN32)
    add_executable(
        ${PROJECT_NAME}
        main.cpp
        env.hpp
        game.cpp
        game_object.cpp
        game_level.cpp
        game_player.cpp
        game_obstacle.cpp
        slot_inventory.cpp
        particle_generator.cpp
        particle_generator_win_area.cpp
        "${CMAKE_BINARY_DIR}/logo.rc"
    )
else ()
    add_executable(
        ${PROJECT_NAME}
        main.cpp
        env.hpp
        game.cpp
        game_object.cpp
        game_level.cpp
        game_player.cpp
        game_obstacle.cpp
        slot_inventory.cpp
        particle_generator.cpp
        particle_generator_win_area.cpp
    )
endif ()

target_link_libraries(${PROJECT_NAME} PRIVATE Engine UIEngine EShape glfw glad glm stb freetype irrKlang rapidxml)

# Copy every resources
add_custom_target(copy_assets
    COMMAND ${CMAKE_COMMAND} -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE} -P ${CMAKE_CURRENT_SOURCE_DIR}/copy-assets.cmake ${PROBLEM}
)
add_dependencies(${PROJECT_NAME} copy_assets)


# target_compile_definitions(${PROJECT_NAME} PRIVATE TEXTURE_DIR="${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Resources/Textures")