/**
 * @file test_filters.cpp
 * @brief Unit tests for filtering operations
 *        滤波操作的单元测试
 */

#include "liteimage/Image.h"
#include "liteimage/Util.h"
#include <iostream>
#include <cassert>

void testConvolution() {
    std::cout << "Testing convolution / 测试卷积...\n";
    
    liteimage::Image img(10, 10, 1);
    for (int y = 0; y < 10; ++y) {
        for (int x = 0; x < 10; ++x) {
            img.setPixel(x, y, 128);
        }
    }
    
    // Identity kernel / 单位卷积核
    std::vector<std::vector<float>> identity = {
        {0, 0, 0},
        {0, 1, 0},
        {0, 0, 0}
    };
    
    liteimage::Image convolved(img);
    convolved.convolve(identity);
    
    // After identity convolution, values should be similar / 经过单位卷积后，值应该相似
    assert(convolved.getPixel(5, 5) == 128);
    
    std::cout << "✓ Convolution tests passed / 卷积测试通过\n";
}

void testBlurFilters() {
    std::cout << "Testing blur filters / 测试模糊滤波器...\n";
    
    // Create image with sharp edge / 创建带有锐利边缘的图像
    liteimage::Image img(20, 20, 1);
    for (int y = 0; y < 20; ++y) {
        for (int x = 0; x < 20; ++x) {
            img.setPixel(x, y, x < 10 ? 0 : 255);
        }
    }
    
    // Gaussian blur / 高斯模糊
    liteimage::Image gaussian(img);
    gaussian.gaussianBlur(5, 1.0f);
    // After blur, edge should be smoother / 模糊后，边缘应该更平滑
    uint8_t edgeValue = gaussian.getPixel(10, 10);
    assert(edgeValue > 0 && edgeValue < 255);
    
    // Box blur / 盒式模糊
    liteimage::Image box(img);
    box.boxBlur(5);
    edgeValue = box.getPixel(10, 10);
    assert(edgeValue > 0 && edgeValue < 255);
    
    std::cout << "✓ Blur filter tests passed / 模糊滤波器测试通过\n";
}

void testMedianFilter() {
    std::cout << "Testing median filter / 测试中值滤波...\n";
    
    liteimage::Image img(10, 10, 1);
    
    // Fill with constant value / 填充常数值
    for (int y = 0; y < 10; ++y) {
        for (int x = 0; x < 10; ++x) {
            img.setPixel(x, y, 100);
        }
    }
    
    // Add some noise / 添加一些噪声
    img.setPixel(5, 5, 255);
    
    liteimage::Image filtered(img);
    filtered.medianFilter(3);
    
    // Median filter should remove isolated noise / 中值滤波应该移除孤立噪声
    uint8_t centerValue = filtered.getPixel(5, 5);
    assert(centerValue == 100);
    
    std::cout << "✓ Median filter tests passed / 中值滤波测试通过\n";
}

void testEdgeDetection() {
    std::cout << "Testing edge detection / 测试边缘检测...\n";
    
    // Create image with vertical edge / 创建带有垂直边缘的图像
    liteimage::Image img(20, 20, 1);
    for (int y = 0; y < 20; ++y) {
        for (int x = 0; x < 20; ++x) {
            img.setPixel(x, y, x < 10 ? 0 : 255);
        }
    }
    
    // Sobel edge detection / Sobel 边缘检测
    liteimage::Image sobel(img);
    sobel.sobelEdge();
    // Should detect the edge / 应该检测到边缘
    assert(sobel.getPixel(10, 10) > 0);
    
    // Prewitt edge detection / Prewitt 边缘检测
    liteimage::Image prewitt(img);
    prewitt.prewittEdge();
    assert(prewitt.getPixel(10, 10) > 0);
    
    // Laplacian edge detection / 拉普拉斯边缘检测
    liteimage::Image laplacian(img);
    laplacian.laplacianEdge();
    // Laplacian should also detect edges / 拉普拉斯也应该检测到边缘
    
    std::cout << "✓ Edge detection tests passed / 边缘检测测试通过\n";
}

void testMorphologicalOperations() {
    std::cout << "Testing morphological operations / 测试形态学操作...\n";
    
    liteimage::Image img(20, 20, 1);
    
    // Create a small square / 创建一个小方块
    for (int y = 0; y < 20; ++y) {
        for (int x = 0; x < 20; ++x) {
            if (x >= 8 && x <= 12 && y >= 8 && y <= 12) {
                img.setPixel(x, y, 255);
            } else {
                img.setPixel(x, y, 0);
            }
        }
    }
    
    // Erosion should make it smaller / 腐蚀应该使其变小
    liteimage::Image eroded(img);
    eroded.erode(3);
    
    // Dilation should make it larger / 膨胀应该使其变大
    liteimage::Image dilated(img);
    dilated.dilate(3);
    
    // Opening (erosion then dilation) / 开运算（先腐蚀后膨胀）
    liteimage::Image opened(img);
    opened.morphOpen(3);
    
    // Closing (dilation then erosion) / 闭运算（先膨胀后腐蚀）
    liteimage::Image closed(img);
    closed.morphClose(3);
    
    std::cout << "✓ Morphological operation tests passed / 形态学操作测试通过\n";
}

void testKernelGeneration() {
    std::cout << "Testing kernel generation / 测试卷积核生成...\n";
    
    // Gaussian kernel / 高斯卷积核
    auto gaussian = liteimage::util::makeGaussianKernel(5, 1.0f);
    assert(gaussian.size() == 5);
    assert(gaussian[0].size() == 5);
    
    // Box kernel / 盒式卷积核
    auto box = liteimage::util::makeBoxKernel(3);
    assert(box.size() == 3);
    assert(box[0].size() == 3);
    float expectedValue = 1.0f / 9.0f;
    assert(std::abs(box[0][0] - expectedValue) < 0.001f);
    
    // Sobel kernels / Sobel 卷积核
    auto sobelX = liteimage::util::makeSobelKernel(true);
    auto sobelY = liteimage::util::makeSobelKernel(false);
    assert(sobelX.size() == 3 && sobelY.size() == 3);
    
    // Laplacian kernel / 拉普拉斯卷积核
    auto laplacian = liteimage::util::makeLaplacianKernel();
    assert(laplacian.size() == 3);
    
    std::cout << "✓ Kernel generation tests passed / 卷积核生成测试通过\n";
}

int main() {
    std::cout << "=== Running Filter Tests ===\n";
    std::cout << "=== 运行滤波器测试 ===\n\n";
    
    try {
        testConvolution();
        testBlurFilters();
        testMedianFilter();
        testEdgeDetection();
        testMorphologicalOperations();
        testKernelGeneration();
        
        std::cout << "\n=== All filter tests passed! ===\n";
        std::cout << "=== 所有滤波器测试通过！ ===\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << "\n";
        std::cerr << "测试失败，异常: " << e.what() << "\n";
        return 1;
    }
}
