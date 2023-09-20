cmake_minimum_required(VERSION 3.15)

project(rapidxml)

add_library(rapidxml dummy.cpp rapidxml_iterators.hpp rapidxml_print.hpp rapidxml_utils.hpp rapidxml.hpp)
target_include_directories(rapidxml PUBLIC ${CMAKE_CURRENT_LIST_DIR})
