/**
 * @file convolution_demo.cpp
 * @brief Demonstration of convolution and filtering operations
 *        卷积和滤波操作的演示
 */

#include "liteimage/Image.h"
#include "liteimage/Util.h"
#include <iostream>

int main() {
    std::cout << "=== LiteImage Convolution Demo ===\n";
    std::cout << "=== LiteImage 卷积演示 ===\n\n";
    
    // Create a test image with some patterns / 创建带有一些图案的测试图像
    std::cout << "Creating test image with patterns...\n";
    std::cout << "创建带有图案的测试图像...\n";
    liteimage::Image img(200, 200, 1);
    
    // Draw a checkerboard pattern / 绘制棋盘图案
    for (int y = 0; y < 200; ++y) {
        for (int x = 0; x < 200; ++x) {
            int value = ((x / 20) + (y / 20)) % 2 == 0 ? 255 : 0;
            img.setPixel(x, y, value);
        }
    }
    img.saveBMP("checkerboard.bmp");
    std::cout << "Original checkerboard saved / 原始棋盘已保存\n";
    
    // Gaussian blur / 高斯模糊
    std::cout << "\nApplying Gaussian blur...\n";
    std::cout << "\n应用高斯模糊...\n";
    liteimage::Image blurred(img);
    blurred.gaussianBlur(5, 1.5f);
    blurred.saveBMP("checkerboard_gaussian.bmp");
    std::cout << "Gaussian blurred image saved / 高斯模糊图像已保存\n";
    
    // Box blur / 盒式模糊
    std::cout << "\nApplying box blur...\n";
    std::cout << "\n应用盒式模糊...\n";
    liteimage::Image boxBlurred(img);
    boxBlurred.boxBlur(5);
    boxBlurred.saveBMP("checkerboard_box.bmp");
    std::cout << "Box blurred image saved / 盒式模糊图像已保存\n";
    
    // Median filter / 中值滤波
    std::cout << "\nApplying median filter...\n";
    std::cout << "\n应用中值滤波...\n";
    liteimage::Image median(img);
    median.medianFilter(5);
    median.saveBMP("checkerboard_median.bmp");
    std::cout << "Median filtered image saved / 中值滤波图像已保存\n";
    
    // Sharpen / 锐化
    std::cout << "\nApplying sharpening...\n";
    std::cout << "\n应用锐化...\n";
    liteimage::Image sharpened(blurred); // Sharpen the blurred image / 锐化模糊图像
    sharpened.sharpen();
    sharpened.saveBMP("checkerboard_sharpened.bmp");
    std::cout << "Sharpened image saved / 锐化图像已保存\n";
    
    // Custom kernel example / 自定义卷积核示例
    std::cout << "\nApplying custom kernel (edge enhancement)...\n";
    std::cout << "\n应用自定义卷积核（边缘增强）...\n";
    std::vector<std::vector<float>> customKernel = {
        {-1, -1, -1},
        {-1,  9, -1},
        {-1, -1, -1}
    };
    
    liteimage::Image custom(img);
    custom.convolve(customKernel, liteimage::Image::BorderType::REPLICATE);
    custom.saveBMP("checkerboard_custom.bmp");
    std::cout << "Custom kernel result saved / 自定义卷积核结果已保存\n";
    
    // Print kernel information / 打印卷积核信息
    std::cout << "\n=== Kernel Information / 卷积核信息 ===\n";
    auto gaussianKernel = liteimage::util::makeGaussianKernel(5, 1.5f);
    liteimage::util::printKernel(gaussianKernel, "Gaussian 5x5, σ=1.5");
    
    auto sobelX = liteimage::util::makeSobelKernel(true);
    liteimage::util::printKernel(sobelX, "Sobel X");
    
    std::cout << "\n=== Demo completed! ===\n";
    std::cout << "=== 演示完成！ ===\n";
    
    return 0;
}
