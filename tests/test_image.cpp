/**
 * @file test_image.cpp
 * @brief Unit tests for Image class basic operations
 *        Image 类基本操作的单元测试
 */

#include "liteimage/Image.h"
#include <iostream>
#include <cassert>

void testConstruction() {
    std::cout << "Testing image construction / 测试图像构造...\n";
    
    // Default constructor / 默认构造函数
    liteimage::Image img1;
    assert(img1.isEmpty());
    assert(img1.getWidth() == 0);
    assert(img1.getHeight() == 0);
    
    // Parameterized constructor / 参数化构造函数
    liteimage::Image img2(100, 100, 1);
    assert(!img2.isEmpty());
    assert(img2.getWidth() == 100);
    assert(img2.getHeight() == 100);
    assert(img2.getChannels() == 1);
    
    // RGB image / RGB 图像
    liteimage::Image img3(50, 50, 3);
    assert(img3.getChannels() == 3);
    
    std::cout << "✓ Construction tests passed / 构造测试通过\n";
}

void testPixelAccess() {
    std::cout << "Testing pixel access / 测试像素访问...\n";
    
    liteimage::Image img(10, 10, 1);
    
    // Set and get pixel / 设置和获取像素
    img.setPixel(5, 5, 128);
    assert(img.getPixel(5, 5) == 128);
    
    img.setPixel(0, 0, 255);
    assert(img.getPixel(0, 0) == 255);
    
    img.setPixel(9, 9, 0);
    assert(img.getPixel(9, 9) == 0);
    
    // RGB image / RGB 图像
    liteimage::Image rgb(10, 10, 3);
    rgb.setPixel(5, 5, 255, 0); // Red / 红色
    rgb.setPixel(5, 5, 128, 1); // Green / 绿色
    rgb.setPixel(5, 5, 64, 2);  // Blue / 蓝色
    
    assert(rgb.getPixel(5, 5, 0) == 255);
    assert(rgb.getPixel(5, 5, 1) == 128);
    assert(rgb.getPixel(5, 5, 2) == 64);
    
    std::cout << "✓ Pixel access tests passed / 像素访问测试通过\n";
}

void testCopyAndMove() {
    std::cout << "Testing copy and move operations / 测试拷贝和移动操作...\n";
    
    liteimage::Image img1(10, 10, 1);
    img1.setPixel(5, 5, 128);
    
    // Copy constructor / 拷贝构造函数
    liteimage::Image img2(img1);
    assert(img2.getPixel(5, 5) == 128);
    assert(img2.getWidth() == 10);
    assert(img2.getHeight() == 10);
    
    // Copy assignment / 拷贝赋值
    liteimage::Image img3;
    img3 = img1;
    assert(img3.getPixel(5, 5) == 128);
    
    // Move constructor / 移动构造函数
    liteimage::Image img4(std::move(img3));
    assert(img4.getPixel(5, 5) == 128);
    assert(img3.isEmpty());
    
    std::cout << "✓ Copy and move tests passed / 拷贝和移动测试通过\n";
}

void testPointOperations() {
    std::cout << "Testing point operations / 测试点操作...\n";
    
    liteimage::Image img(10, 10, 1);
    
    // Fill with value / 填充值
    for (int y = 0; y < 10; ++y) {
        for (int x = 0; x < 10; ++x) {
            img.setPixel(x, y, 100);
        }
    }
    
    // Invert / 反转
    img.invert();
    assert(img.getPixel(0, 0) == 155); // 255 - 100 = 155
    
    // Threshold / 阈值
    img.threshold(128);
    assert(img.getPixel(0, 0) == 255);
    
    // Brightness adjustment / 亮度调整
    liteimage::Image img2(10, 10, 1);
    for (int y = 0; y < 10; ++y) {
        for (int x = 0; x < 10; ++x) {
            img2.setPixel(x, y, 100);
        }
    }
    img2.adjustBrightness(50);
    assert(img2.getPixel(0, 0) == 150);
    
    std::cout << "✓ Point operations tests passed / 点操作测试通过\n";
}

void testChannelOperations() {
    std::cout << "Testing channel operations / 测试通道操作...\n";
    
    // Create RGB image / 创建 RGB 图像
    liteimage::Image rgb(10, 10, 3);
    for (int y = 0; y < 10; ++y) {
        for (int x = 0; x < 10; ++x) {
            rgb.setPixel(x, y, 255, 0);
            rgb.setPixel(x, y, 128, 1);
            rgb.setPixel(x, y, 64, 2);
        }
    }
    
    // Convert to grayscale / 转换为灰度
    rgb.toGray();
    assert(rgb.getChannels() == 1);
    
    // Split and merge / 分离和合并
    liteimage::Image rgb2(5, 5, 3);
    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 5; ++x) {
            rgb2.setPixel(x, y, 100, 0);
            rgb2.setPixel(x, y, 150, 1);
            rgb2.setPixel(x, y, 200, 2);
        }
    }
    
    std::vector<liteimage::Image> channels;
    rgb2.split(channels);
    assert(channels.size() == 3);
    assert(channels[0].getChannels() == 1);
    assert(channels[0].getPixel(0, 0) == 100);
    assert(channels[1].getPixel(0, 0) == 150);
    assert(channels[2].getPixel(0, 0) == 200);
    
    liteimage::Image merged = liteimage::Image::merge(channels);
    assert(merged.getChannels() == 3);
    assert(merged.getPixel(0, 0, 0) == 100);
    assert(merged.getPixel(0, 0, 1) == 150);
    assert(merged.getPixel(0, 0, 2) == 200);
    
    std::cout << "✓ Channel operations tests passed / 通道操作测试通过\n";
}

void testGeometricOperations() {
    std::cout << "Testing geometric operations / 测试几何操作...\n";
    
    liteimage::Image img(10, 10, 1);
    for (int y = 0; y < 10; ++y) {
        for (int x = 0; x < 10; ++x) {
            img.setPixel(x, y, x * 25);
        }
    }
    
    // Flip / 翻转
    liteimage::Image flipped(img);
    flipped.flip(true, false);
    assert(flipped.getPixel(0, 0) == img.getPixel(9, 0));
    
    // Crop / 裁剪
    liteimage::Image cropped = img.crop(2, 2, 5, 5);
    assert(cropped.getWidth() == 5);
    assert(cropped.getHeight() == 5);
    assert(cropped.getPixel(0, 0) == img.getPixel(2, 2));
    
    // Resize / 调整大小
    liteimage::Image resized(img);
    resized.resize(20, 20, false);
    assert(resized.getWidth() == 20);
    assert(resized.getHeight() == 20);
    
    std::cout << "✓ Geometric operations tests passed / 几何操作测试通过\n";
}

int main() {
    std::cout << "=== Running Image Class Tests ===\n";
    std::cout << "=== 运行 Image 类测试 ===\n\n";
    
    try {
        testConstruction();
        testPixelAccess();
        testCopyAndMove();
        testPointOperations();
        testChannelOperations();
        testGeometricOperations();
        
        std::cout << "\n=== All tests passed! ===\n";
        std::cout << "=== 所有测试通过！ ===\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << "\n";
        std::cerr << "测试失败，异常: " << e.what() << "\n";
        return 1;
    }
}
