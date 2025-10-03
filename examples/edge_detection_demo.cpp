/**
 * @file edge_detection_demo.cpp
 * @brief Demonstration of edge detection algorithms
 *        边缘检测算法的演示
 */

#include "liteimage/Image.h"
#include "liteimage/Util.h"
#include <iostream>

int main() {
    std::cout << "=== LiteImage Edge Detection Demo ===\n";
    std::cout << "=== LiteImage 边缘检测演示 ===\n\n";
    
    // Create a test image with shapes / 创建带有形状的测试图像
    std::cout << "Creating test image with geometric shapes...\n";
    std::cout << "创建带有几何形状的测试图像...\n";
    liteimage::Image img(300, 300, 1);
    
    // Fill background / 填充背景
    for (int y = 0; y < 300; ++y) {
        for (int x = 0; x < 300; ++x) {
            img.setPixel(x, y, 50);
        }
    }
    
    // Draw a rectangle / 绘制矩形
    for (int y = 50; y < 150; ++y) {
        for (int x = 50; x < 150; ++x) {
            img.setPixel(x, y, 200);
        }
    }
    
    // Draw a circle / 绘制圆形
    int centerX = 200;
    int centerY = 200;
    int radius = 50;
    for (int y = 0; y < 300; ++y) {
        for (int x = 0; x < 300; ++x) {
            int dx = x - centerX;
            int dy = y - centerY;
            if (dx * dx + dy * dy <= radius * radius) {
                img.setPixel(x, y, 180);
            }
        }
    }
    
    // Draw a triangle / 绘制三角形
    for (int y = 50; y < 150; ++y) {
        for (int x = 200; x < 300; ++x) {
            if (x - 200 > (y - 50) / 2) {
                img.setPixel(x, y, 220);
            }
        }
    }
    
    img.saveBMP("shapes_original.bmp");
    std::cout << "Original image with shapes saved / 带形状的原始图像已保存\n";
    
    // Sobel edge detection / Sobel 边缘检测
    std::cout << "\nApplying Sobel edge detection...\n";
    std::cout << "\n应用 Sobel 边缘检测...\n";
    liteimage::Image sobel(img);
    sobel.sobelEdge();
    sobel.saveBMP("shapes_sobel.bmp");
    std::cout << "Sobel edge detection result saved / Sobel 边缘检测结果已保存\n";
    
    // Prewitt edge detection / Prewitt 边缘检测
    std::cout << "\nApplying Prewitt edge detection...\n";
    std::cout << "\n应用 Prewitt 边缘检测...\n";
    liteimage::Image prewitt(img);
    prewitt.prewittEdge();
    prewitt.saveBMP("shapes_prewitt.bmp");
    std::cout << "Prewitt edge detection result saved / Prewitt 边缘检测结果已保存\n";
    
    // Laplacian edge detection / 拉普拉斯边缘检测
    std::cout << "\nApplying Laplacian edge detection...\n";
    std::cout << "\n应用拉普拉斯边缘检测...\n";
    liteimage::Image laplacian(img);
    laplacian.laplacianEdge();
    laplacian.saveBMP("shapes_laplacian.bmp");
    std::cout << "Laplacian edge detection result saved / 拉普拉斯边缘检测结果已保存\n";
    
    // Canny edge detection / Canny 边缘检测
    std::cout << "\nApplying Canny edge detection...\n";
    std::cout << "\n应用 Canny 边缘检测...\n";
    liteimage::Image canny(img);
    canny.cannyEdge(50, 150);
    canny.saveBMP("shapes_canny.bmp");
    std::cout << "Canny edge detection result saved / Canny 边缘检测结果已保存\n";
    
    // Compare with and without blur / 对比有无模糊的效果
    std::cout << "\nComparing Sobel with and without Gaussian blur...\n";
    std::cout << "\n对比有无高斯模糊的 Sobel 效果...\n";
    
    liteimage::Image sobelNoBlur(img);
    sobelNoBlur.sobelEdge();
    sobelNoBlur.saveBMP("shapes_sobel_no_blur.bmp");
    
    liteimage::Image sobelWithBlur(img);
    sobelWithBlur.gaussianBlur(5, 1.4f);
    sobelWithBlur.sobelEdge();
    sobelWithBlur.saveBMP("shapes_sobel_with_blur.bmp");
    std::cout << "Comparison images saved / 对比图像已保存\n";
    
    // Demonstrate morphological operations on edges / 演示边缘的形态学操作
    std::cout << "\nApplying morphological operations to Sobel edges...\n";
    std::cout << "\n对 Sobel 边缘应用形态学操作...\n";
    
    liteimage::Image sobelEroded(sobel);
    sobelEroded.erode(3);
    sobelEroded.saveBMP("shapes_sobel_eroded.bmp");
    std::cout << "- Eroded edges saved / 腐蚀边缘已保存\n";
    
    liteimage::Image sobelDilated(sobel);
    sobelDilated.dilate(3);
    sobelDilated.saveBMP("shapes_sobel_dilated.bmp");
    std::cout << "- Dilated edges saved / 膨胀边缘已保存\n";
    
    liteimage::Image sobelClosed(sobel);
    sobelClosed.morphClose(3);
    sobelClosed.saveBMP("shapes_sobel_closed.bmp");
    std::cout << "- Morphologically closed edges saved / 形态学闭运算边缘已保存\n";
    
    std::cout << "\n=== Demo completed! ===\n";
    std::cout << "=== 演示完成！ ===\n";
    std::cout << "\nCheck the output BMP files to see the results.\n";
    std::cout << "查看输出的 BMP 文件以查看结果。\n";
    
    return 0;
}
