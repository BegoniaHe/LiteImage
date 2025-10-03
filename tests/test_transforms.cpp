/**
 * @file test_transforms.cpp
 * @brief Unit tests for geometric transformations
 *        几何变换的单元测试
 */

#include "liteimage/Image.h"
#include "liteimage/Util.h"
#include <iostream>
#include <cassert>
#include <cmath>

void testFlip() {
    std::cout << "Testing flip operations / 测试翻转操作...\n";
    
    liteimage::Image img(5, 5, 1);
    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 5; ++x) {
            img.setPixel(x, y, x + y * 10);
        }
    }
    
    // Horizontal flip / 水平翻转
    liteimage::Image hFlip(img);
    hFlip.flip(true, false);
    assert(hFlip.getPixel(0, 0) == img.getPixel(4, 0));
    assert(hFlip.getPixel(4, 0) == img.getPixel(0, 0));
    
    // Vertical flip / 垂直翻转
    liteimage::Image vFlip(img);
    vFlip.flip(false, true);
    assert(vFlip.getPixel(0, 0) == img.getPixel(0, 4));
    assert(vFlip.getPixel(0, 4) == img.getPixel(0, 0));
    
    std::cout << "✓ Flip tests passed / 翻转测试通过\n";
}

void testCrop() {
    std::cout << "Testing crop operation / 测试裁剪操作...\n";
    
    liteimage::Image img(10, 10, 1);
    for (int y = 0; y < 10; ++y) {
        for (int x = 0; x < 10; ++x) {
            img.setPixel(x, y, x + y * 10);
        }
    }
    
    liteimage::Image cropped = img.crop(2, 3, 5, 4);
    assert(cropped.getWidth() == 5);
    assert(cropped.getHeight() == 4);
    assert(cropped.getPixel(0, 0) == img.getPixel(2, 3));
    assert(cropped.getPixel(4, 3) == img.getPixel(6, 6));
    
    std::cout << "✓ Crop tests passed / 裁剪测试通过\n";
}

void testResize() {
    std::cout << "Testing resize operation / 测试调整大小操作...\n";
    
    liteimage::Image img(10, 10, 1);
    for (int y = 0; y < 10; ++y) {
        for (int x = 0; x < 10; ++x) {
            img.setPixel(x, y, 100);
        }
    }
    
    // Upscale / 放大
    liteimage::Image upscaled(img);
    upscaled.resize(20, 20, false);
    assert(upscaled.getWidth() == 20);
    assert(upscaled.getHeight() == 20);
    
    // Downscale / 缩小
    liteimage::Image downscaled(img);
    downscaled.resize(5, 5, false);
    assert(downscaled.getWidth() == 5);
    assert(downscaled.getHeight() == 5);
    
    std::cout << "✓ Resize tests passed / 调整大小测试通过\n";
}

void testRotation() {
    std::cout << "Testing rotation operation / 测试旋转操作...\n";
    
    liteimage::Image img(20, 20, 1);
    for (int y = 0; y < 20; ++y) {
        for (int x = 0; x < 20; ++x) {
            img.setPixel(x, y, 128);
        }
    }
    
    // Create a cross pattern / 创建十字图案
    for (int i = 0; i < 20; ++i) {
        img.setPixel(10, i, 255);
        img.setPixel(i, 10, 255);
    }
    
    liteimage::Image rotated(img);
    rotated.rotate(90.0f);
    
    // Basic dimension check / 基本尺寸检查
    assert(rotated.getWidth() == img.getWidth());
    assert(rotated.getHeight() == img.getHeight());
    
    std::cout << "✓ Rotation tests passed / 旋转测试通过\n";
}

void testAffineTransform() {
    std::cout << "Testing affine transformation / 测试仿射变换...\n";
    
    liteimage::Image img(10, 10, 1);
    for (int y = 0; y < 10; ++y) {
        for (int x = 0; x < 10; ++x) {
            img.setPixel(x, y, 100);
        }
    }
    
    // Identity matrix / 单位矩阵
    std::vector<std::vector<float>> identity = {
        {1.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 1.0f}
    };
    
    liteimage::Image transformed(img);
    transformed.affineTransform(identity);
    
    // After identity transform, image should be similar / 经过单位变换后，图像应该相似
    assert(transformed.getWidth() == img.getWidth());
    assert(transformed.getHeight() == img.getHeight());
    
    std::cout << "✓ Affine transformation tests passed / 仿射变换测试通过\n";
}

void testUtilityMatrices() {
    std::cout << "Testing utility matrix functions / 测试工具矩阵函数...\n";
    
    // Rotation matrix / 旋转矩阵
    auto rotMatrix = liteimage::util::makeRotationMatrix(90.0f, 0.0f, 0.0f);
    assert(rotMatrix.size() == 3);
    assert(rotMatrix[0].size() == 3);
    
    // Scaling matrix / 缩放矩阵
    auto scaleMatrix = liteimage::util::makeScalingMatrix(2.0f, 2.0f);
    assert(scaleMatrix.size() == 3);
    assert(scaleMatrix[0][0] == 2.0f);
    assert(scaleMatrix[1][1] == 2.0f);
    
    // Translation matrix / 平移矩阵
    auto transMatrix = liteimage::util::makeTranslationMatrix(10.0f, 20.0f);
    assert(transMatrix.size() == 3);
    assert(transMatrix[0][2] == 10.0f);
    assert(transMatrix[1][2] == 20.0f);
    
    std::cout << "✓ Utility matrix tests passed / 工具矩阵测试通过\n";
}

int main() {
    std::cout << "=== Running Transformation Tests ===\n";
    std::cout << "=== 运行变换测试 ===\n\n";
    
    try {
        testFlip();
        testCrop();
        testResize();
        testRotation();
        testAffineTransform();
        testUtilityMatrices();
        
        std::cout << "\n=== All transformation tests passed! ===\n";
        std::cout << "=== 所有变换测试通过！ ===\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << "\n";
        std::cerr << "测试失败，异常: " << e.what() << "\n";
        return 1;
    }
}
