cmake_minimum_required(VERSION 3.15)

project(irrKlang)

add_library(irrKlang INTERFACE)
target_include_directories(irrKlang INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include/")

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(PATH_DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Debug")
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(PATH_DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Release")
else()
    message("No Build mode information, can't specify destination for dll/a.")
endif()

if (WIN32)
    message("COPY DLLs for Windows.")
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/bin/win32-visualStudio/ikpMP3.dll DESTINATION "${PATH_DESTINATION}")
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/bin/win32-visualStudio/irrKlang.dll DESTINATION "${PATH_DESTINATION}")
    target_link_libraries(irrKlang INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/lib/Win32-visualStudio/irrKlang.lib")
elseif (UNIX)
    message("COPY As for Unix.")
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/bin/linux-gcc/ikpMP3.so DESTINATION "${PATH_DESTINATION}")
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/bin/linux-gcc/irrKlang.so DESTINATION "${PATH_DESTINATION}")
    target_link_libraries(irrKlang INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/lib/Win32-gcc/irrKlang.a")
endif ()

# -DCMAKE_BUILD_TYPE=Debug