cmake_minimum_required(VERSION 3.16)

project(bmp_watermark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(watermark
    src/main.cpp
    src/bmp.cpp
    src/watermark.cpp
)   

enable_testing()

add_executable(bmp_test
    tests/bmp_test.cpp
    src/bmp.cpp
)

target_include_directories(bmp_test PRIVATE src)

add_executable(watermark_test
    tests/watermark_test.cpp
    src/bmp.cpp
    src/watermark.cpp
)

target_include_directories(watermark_test PRIVATE src)

add_test(NAME BMPTest
    COMMAND bmp_test
    ${CMAKE_CURRENT_SOURCE_DIR}/examples/original.bmp
    ${CMAKE_CURRENT_BINARY_DIR}/bmp-copy.bmp
)

add_test(NAME WatermarkTest
    COMMAND watermark_test
    ${CMAKE_CURRENT_SOURCE_DIR}/examples/original.bmp
    ${CMAKE_CURRENT_SOURCE_DIR}/examples/watermark.bmp
    ${CMAKE_CURRENT_SOURCE_DIR}/examples/expected.bmp
)

add_test(NAME MissingArgumentsTest COMMAND watermark)

set_tests_properties(MissingArgumentsTest PROPERTIES
    WILL_FAIL TRUE
)