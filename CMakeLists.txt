# CMakeLists.txt for LiteImage Project
# LiteImage 项目构建配置文件

cmake_minimum_required(VERSION 3.10)
project(LiteImage VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard / 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler options / 编译器选项
if(MSVC)
    add_compile_options(/W4 /WX-)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Include directories / 包含目录
include_directories(${PROJECT_SOURCE_DIR}/include)

# Library source files / 库源文件
set(LITEIMAGE_SOURCES
    src/Image.cpp
    src/ImageIO.cpp
    src/ImageTransform.cpp
    src/ImageFilter.cpp
    src/Util.cpp
)

# Create static library / 创建静态库
add_library(liteimage STATIC ${LITEIMAGE_SOURCES})

# Header files for installation / 用于安装的头文件
set(LITEIMAGE_HEADERS
    include/liteimage/Image.h
    include/liteimage/Util.h
)

# Examples / 示例程序
option(BUILD_EXAMPLES "Build example programs" ON)
if(BUILD_EXAMPLES)
    add_executable(basic_usage examples/basic_usage.cpp)
    target_link_libraries(basic_usage liteimage)

    add_executable(convolution_demo examples/convolution_demo.cpp)
    target_link_libraries(convolution_demo liteimage)

    add_executable(affine_transform_demo examples/affine_transform_demo.cpp)
    target_link_libraries(affine_transform_demo liteimage)

    add_executable(edge_detection_demo examples/edge_detection_demo.cpp)
    target_link_libraries(edge_detection_demo liteimage)
endif()

# Tests / 测试程序
option(BUILD_TESTS "Build test programs" ON)
if(BUILD_TESTS)
    add_executable(test_image tests/test_image.cpp)
    target_link_libraries(test_image liteimage)

    add_executable(test_io tests/test_io.cpp)
    target_link_libraries(test_io liteimage)

    add_executable(test_transforms tests/test_transforms.cpp)
    target_link_libraries(test_transforms liteimage)

    add_executable(test_filters tests/test_filters.cpp)
    target_link_libraries(test_filters liteimage)
endif()

# Installation / 安装配置
install(TARGETS liteimage
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

install(FILES ${LITEIMAGE_HEADERS}
    DESTINATION include/liteimage
)
