/**
 * @file affine_transform_demo.cpp
 * @brief Demonstration of geometric transformations
 *        几何变换的演示
 */

#include "liteimage/Image.h"
#include "liteimage/Util.h"
#include <iostream>

int main() {
    std::cout << "=== LiteImage Affine Transform Demo ===\n";
    std::cout << "=== LiteImage 仿射变换演示 ===\n\n";
    
    // Create a test image with a pattern / 创建带有图案的测试图像
    std::cout << "Creating test image...\n";
    std::cout << "创建测试图像...\n";
    liteimage::Image img(200, 200, 1);
    
    // Draw a cross pattern / 绘制十字图案
    for (int y = 0; y < 200; ++y) {
        for (int x = 0; x < 200; ++x) {
            if (std::abs(x - 100) < 10 || std::abs(y - 100) < 10) {
                img.setPixel(x, y, 255);
            } else {
                img.setPixel(x, y, 50);
            }
        }
    }
    
    // Add some corner markers / 添加一些角标记
    for (int i = 0; i < 20; ++i) {
        for (int j = 0; j < 20; ++j) {
            img.setPixel(i, j, 200);           // Top-left / 左上
            img.setPixel(180 + i, j, 200);     // Top-right / 右上
            img.setPixel(i, 180 + j, 200);     // Bottom-left / 左下
            img.setPixel(180 + i, 180 + j, 200); // Bottom-right / 右下
        }
    }
    
    img.saveBMP("transform_original.bmp");
    std::cout << "Original image saved / 原始图像已保存\n";
    
    // Rotation / 旋转
    std::cout << "\nApplying rotation (45 degrees)...\n";
    std::cout << "\n应用旋转（45度）...\n";
    liteimage::Image rotated(img);
    rotated.rotate(45.0f);
    rotated.saveBMP("transform_rotated.bmp");
    std::cout << "Rotated image saved / 旋转图像已保存\n";
    
    // Flip horizontal / 水平翻转
    std::cout << "\nApplying horizontal flip...\n";
    std::cout << "\n应用水平翻转...\n";
    liteimage::Image flippedH(img);
    flippedH.flip(true, false);
    flippedH.saveBMP("transform_flip_h.bmp");
    std::cout << "Horizontally flipped image saved / 水平翻转图像已保存\n";
    
    // Flip vertical / 垂直翻转
    std::cout << "\nApplying vertical flip...\n";
    std::cout << "\n应用垂直翻转...\n";
    liteimage::Image flippedV(img);
    flippedV.flip(false, true);
    flippedV.saveBMP("transform_flip_v.bmp");
    std::cout << "Vertically flipped image saved / 垂直翻转图像已保存\n";
    
    // Flip both / 双向翻转
    std::cout << "\nApplying both flips...\n";
    std::cout << "\n应用双向翻转...\n";
    liteimage::Image flippedBoth(img);
    flippedBoth.flip(true, true);
    flippedBoth.saveBMP("transform_flip_both.bmp");
    std::cout << "Both-ways flipped image saved / 双向翻转图像已保存\n";
    
    // Resize / 调整大小
    std::cout << "\nResizing to 100x100 (bilinear)...\n";
    std::cout << "\n调整大小到 100x100（双线性）...\n";
    liteimage::Image resized(img);
    resized.resize(100, 100, true);
    resized.saveBMP("transform_resized.bmp");
    std::cout << "Resized image saved / 调整大小图像已保存\n";
    
    // Crop / 裁剪
    std::cout << "\nCropping center 100x100 region...\n";
    std::cout << "\n裁剪中心 100x100 区域...\n";
    liteimage::Image cropped = img.crop(50, 50, 100, 100);
    cropped.saveBMP("transform_cropped.bmp");
    std::cout << "Cropped image saved / 裁剪图像已保存\n";
    
    // Custom affine transformation / 自定义仿射变换
    std::cout << "\nApplying custom affine transformation (shear)...\n";
    std::cout << "\n应用自定义仿射变换（剪切）...\n";
    
    // Shear matrix / 剪切矩阵
    std::vector<std::vector<float>> shearMatrix = {
        {1.0f, 0.3f, 0.0f},
        {0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 1.0f}
    };
    
    liteimage::Image sheared(img);
    sheared.affineTransform(shearMatrix);
    sheared.saveBMP("transform_sheared.bmp");
    std::cout << "Sheared image saved / 剪切图像已保存\n";
    
    // Using utility matrices / 使用工具矩阵
    std::cout << "\nUsing utility matrix functions...\n";
    std::cout << "\n使用工具矩阵函数...\n";
    
    auto rotMatrix = liteimage::util::makeRotationMatrix(30.0f, 100.0f, 100.0f);
    std::cout << "Rotation matrix created / 旋转矩阵已创建\n";
    
    auto scaleMatrix = liteimage::util::makeScalingMatrix(1.5f, 1.5f);
    std::cout << "Scaling matrix created / 缩放矩阵已创建\n";
    
    auto transMatrix = liteimage::util::makeTranslationMatrix(50.0f, 50.0f);
    std::cout << "Translation matrix created / 平移矩阵已创建\n";
    
    std::cout << "\n=== Demo completed! ===\n";
    std::cout << "=== 演示完成！ ===\n";
    
    return 0;
}
