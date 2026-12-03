cmake_minimum_required(VERSION 3.16)
project(TextAnalyser LANGUAGES CXX)

# --- Language settings -------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # lets the editor read the real flags

# --- The class, built once as a library --------------------------------
add_library(text_analyser_lib src/TextAnalyser.cpp)
target_include_directories(text_analyser_lib PUBLIC src)
target_compile_options(text_analyser_lib PRIVATE -Wall -Wextra)

# --- The command line program -------------------------------------------
add_executable(analyser src/main.cpp)
target_link_libraries(analyser PRIVATE text_analyser_lib)

# --- The tests ----------------------------------------------------------
enable_testing()

add_executable(test_analyser tests/test_analyser.cpp)
target_link_libraries(test_analyser PRIVATE text_analyser_lib)
# assert() is removed when NDEBUG is defined (Release builds), so keep it on
target_compile_options(test_analyser PRIVATE -UNDEBUG)

# The test opens "samples/example.txt", a relative path, so run it from here
add_test(
    NAME analyser_tests
    COMMAND test_analyser
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
)
