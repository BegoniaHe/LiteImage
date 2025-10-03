/**
 * @file test_io.cpp
 * @brief Unit tests for image I/O operations
 *        图像输入输出操作的单元测试
 */

#include "liteimage/Image.h"
#include "liteimage/Util.h"
#include <iostream>
#include <cassert>

void testBMPIO() {
    std::cout << "Testing BMP I/O / 测试 BMP 输入输出...\n";
    
    // Create test image / 创建测试图像
    liteimage::Image img(50, 50, 1);
    for (int y = 0; y < 50; ++y) {
        for (int x = 0; x < 50; ++x) {
            img.setPixel(x, y, (x + y) % 256);
        }
    }
    
    // Save BMP / 保存 BMP
    bool saved = img.saveBMP("test_output.bmp");
    assert(saved && "Failed to save BMP / 保存 BMP 失败");
    
    // Load BMP / 加载 BMP
    liteimage::Image loaded;
    bool loadedSuccess = loaded.loadBMP("test_output.bmp");
    assert(loadedSuccess && "Failed to load BMP / 加载 BMP 失败");
    
    // Verify dimensions / 验证尺寸
    assert(loaded.getWidth() == 50);
    assert(loaded.getHeight() == 50);
    assert(loaded.getChannels() == 1);
    
    // Verify some pixel values / 验证一些像素值
    assert(loaded.getPixel(0, 0) == img.getPixel(0, 0));
    assert(loaded.getPixel(25, 25) == img.getPixel(25, 25));
    assert(loaded.getPixel(49, 49) == img.getPixel(49, 49));
    
    std::cout << "✓ BMP I/O tests passed / BMP 输入输出测试通过\n";
}

void testRGBBMP() {
    std::cout << "Testing RGB BMP I/O / 测试 RGB BMP 输入输出...\n";
    
    // Create RGB test image / 创建 RGB 测试图像
    liteimage::Image rgb(30, 30, 3);
    for (int y = 0; y < 30; ++y) {
        for (int x = 0; x < 30; ++x) {
            rgb.setPixel(x, y, x * 8, 0);      // Red gradient / 红色渐变
            rgb.setPixel(x, y, y * 8, 1);      // Green gradient / 绿色渐变
            rgb.setPixel(x, y, (x + y) * 4, 2); // Blue gradient / 蓝色渐变
        }
    }
    
    // Save and load / 保存和加载
    bool saved = rgb.saveBMP("test_rgb.bmp");
    assert(saved && "Failed to save RGB BMP / 保存 RGB BMP 失败");
    
    liteimage::Image loaded;
    bool loadedSuccess = loaded.loadBMP("test_rgb.bmp");
    assert(loadedSuccess && "Failed to load RGB BMP / 加载 RGB BMP 失败");
    
    // Verify / 验证
    assert(loaded.getChannels() == 3);
    assert(loaded.getPixel(10, 10, 0) == rgb.getPixel(10, 10, 0));
    assert(loaded.getPixel(10, 10, 1) == rgb.getPixel(10, 10, 1));
    assert(loaded.getPixel(10, 10, 2) == rgb.getPixel(10, 10, 2));
    
    std::cout << "✓ RGB BMP I/O tests passed / RGB BMP 输入输出测试通过\n";
}

void testAutoLoadFunction() {
    std::cout << "Testing auto-load function / 测试自动加载功能...\n";
    
    // Create and save a test image / 创建并保存测试图像
    liteimage::Image img(20, 20, 1);
    for (int y = 0; y < 20; ++y) {
        for (int x = 0; x < 20; ++x) {
            img.setPixel(x, y, (x * y) % 256);
        }
    }
    img.saveBMP("test_auto_load.bmp");
    
    // Use generic load function / 使用通用加载函数
    liteimage::Image loaded;
    bool success = loaded.load("test_auto_load.bmp");
    assert(success && "Auto-load failed / 自动加载失败");
    
    // Verify / 验证
    assert(loaded.getWidth() == 20);
    assert(loaded.getHeight() == 20);
    assert(loaded.getPixel(10, 10) == img.getPixel(10, 10));
    
    std::cout << "✓ Auto-load tests passed / 自动加载测试通过\n";
}

void testFileUtilities() {
    std::cout << "Testing file utilities / 测试文件工具...\n";
    
    // Test extension extraction / 测试扩展名提取
    assert(liteimage::util::getFileExtension("image.bmp") == "bmp");
    assert(liteimage::util::getFileExtension("photo.jpg") == "jpg");
    assert(liteimage::util::getFileExtension("IMAGE.BMP") == "bmp");
    assert(liteimage::util::getFileExtension("picture.PNG") == "png");
    assert(liteimage::util::getFileExtension("no_extension") == "");
    
    // Test file existence / 测试文件存在性
    liteimage::Image img(10, 10, 1);
    img.saveBMP("test_exist.bmp");
    assert(liteimage::util::fileExists("test_exist.bmp"));
    assert(!liteimage::util::fileExists("nonexistent_file.bmp"));
    
    std::cout << "✓ File utility tests passed / 文件工具测试通过\n";
}

int main() {
    std::cout << "=== Running I/O Tests ===\n";
    std::cout << "=== 运行输入输出测试 ===\n\n";
    
    try {
        testBMPIO();
        testRGBBMP();
        testAutoLoadFunction();
        testFileUtilities();
        
        std::cout << "\n=== All I/O tests passed! ===\n";
        std::cout << "=== 所有输入输出测试通过！ ===\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << "\n";
        std::cerr << "测试失败，异常: " << e.what() << "\n";
        return 1;
    }
}
