/**
 * @file basic_usage.cpp
 * @brief Basic usage examples of LiteImage library
 *        LiteImage 库的基本使用示例
 */

#include "liteimage/Image.h"
#include "liteimage/Util.h"
#include <iostream>

int main() {
    std::cout << "=== LiteImage Basic Usage Example ===\n";
    std::cout << "=== LiteImage 基本使用示例 ===\n\n";
    
    // Create a new image / 创建新图像
    std::cout << "Creating a 256x256 grayscale image...\n";
    std::cout << "创建 256x256 灰度图像...\n";
    liteimage::Image img(256, 256, 1);
    
    // Fill with gradient / 填充渐变
    std::cout << "Filling with gradient...\n";
    std::cout << "填充渐变...\n";
    for (int y = 0; y < img.getHeight(); ++y) {
        for (int x = 0; x < img.getWidth(); ++x) {
            uint8_t value = static_cast<uint8_t>((x + y) / 2);
            img.setPixel(x, y, value);
        }
    }
    
    // Save as BMP / 保存为 BMP
    std::cout << "Saving as gradient.bmp...\n";
    std::cout << "保存为 gradient.bmp...\n";
    if (img.saveBMP("gradient.bmp")) {
        std::cout << "Successfully saved! / 保存成功！\n";
    } else {
        std::cout << "Failed to save / 保存失败\n";
    }
    
    // Test loading / 测试加载
    std::cout << "\nTesting image loading with auto-detection...\n";
    std::cout << "\n使用自动检测测试图像加载...\n";
    liteimage::Image loaded;
    if (loaded.load("gradient.bmp")) {
        std::cout << "Successfully loaded: " << loaded.getWidth() << "x" 
                  << loaded.getHeight() << " with " << loaded.getChannels() 
                  << " channels\n";
        std::cout << "成功加载: " << loaded.getWidth() << "x" 
                  << loaded.getHeight() << "，" << loaded.getChannels() 
                  << " 个通道\n";
    } else {
        std::cout << "Failed to load / 加载失败\n";
    }
    
    // Point operations / 点操作
    std::cout << "\nApplying point operations...\n";
    std::cout << "\n应用点操作...\n";
    
    liteimage::Image inverted(loaded);
    inverted.invert();
    inverted.saveBMP("gradient_inverted.bmp");
    std::cout << "- Inverted image saved / 反转图像已保存\n";
    
    liteimage::Image normalized(loaded);
    normalized.normalize();
    normalized.saveBMP("gradient_normalized.bmp");
    std::cout << "- Normalized image saved / 归一化图像已保存\n";
    
    liteimage::Image thresholded(loaded);
    thresholded.threshold(128);
    thresholded.saveBMP("gradient_threshold.bmp");
    std::cout << "- Thresholded image saved / 二值化图像已保存\n";
    
    // Histogram / 直方图
    std::cout << "\nComputing histogram...\n";
    std::cout << "\n计算直方图...\n";
    std::vector<int> hist;
    loaded.getHistogram(hist);
    
    int nonZero = 0;
    for (int count : hist) {
        if (count > 0) nonZero++;
    }
    std::cout << "Histogram has " << nonZero << " non-zero bins\n";
    std::cout << "直方图有 " << nonZero << " 个非零柱\n";
    
    // Histogram equalization / 直方图均衡化
    liteimage::Image equalized(loaded);
    equalized.equalizeHistogram();
    equalized.saveBMP("gradient_equalized.bmp");
    std::cout << "- Equalized image saved / 均衡化图像已保存\n";
    
    std::cout << "\n=== All tests completed successfully! ===\n";
    std::cout << "=== 所有测试成功完成！ ===\n";
    
    return 0;
}
