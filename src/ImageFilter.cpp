/**
 * @file ImageFilter.cpp
 * @brief Implementation of image filtering operations
 *        图像滤波操作的实现
 */

#include "liteimage/Image.h"
#include "liteimage/Util.h"
#include <cmath>
#include <algorithm>
#include <vector>
#include <cassert>

namespace liteimage
{

    // ========== Convolution / 卷积 ==========

    void Image::convolve(const std::vector<std::vector<float>> &kernel, BorderType borderType)
    {
        assert(!kernel.empty() && !kernel[0].empty() && "Kernel cannot be empty / 卷积核不能为空");

        int kSize = static_cast<int>(kernel.size());
        int kHalf = kSize / 2;

        // Verify kernel is square / 验证卷积核是方阵
        for (const auto &row : kernel)
        {
            assert(static_cast<int>(row.size()) == kSize && "Kernel must be square / 卷积核必须是方阵");
        }

        Image temp(*this);

        for (int y = 0; y < height_; ++y)
        {
            for (int x = 0; x < width_; ++x)
            {
                for (int c = 0; c < channels_; ++c)
                {
                    float sum = 0.0f;

                    // Apply kernel / 应用卷积核
                    for (int ky = 0; ky < kSize; ++ky)
                    {
                        for (int kx = 0; kx < kSize; ++kx)
                        {
                            int ix = x + kx - kHalf;
                            int iy = y + ky - kHalf;

                            uint8_t pixelValue;

                            // Handle borders / 处理边界
                            if (ix < 0 || ix >= width_ || iy < 0 || iy >= height_)
                            {
                                switch (borderType)
                                {
                                case BorderType::CONSTANT:
                                    pixelValue = 0;
                                    break;
                                case BorderType::REPLICATE:
                                    ix = std::max(0, std::min(width_ - 1, ix));
                                    iy = std::max(0, std::min(height_ - 1, iy));
                                    pixelValue = temp.getPixel(ix, iy, c);
                                    break;
                                case BorderType::REFLECT:
                                    if (ix < 0)
                                        ix = -ix;
                                    if (ix >= width_)
                                        ix = 2 * width_ - ix - 2;
                                    if (iy < 0)
                                        iy = -iy;
                                    if (iy >= height_)
                                        iy = 2 * height_ - iy - 2;
                                    ix = std::max(0, std::min(width_ - 1, ix));
                                    iy = std::max(0, std::min(height_ - 1, iy));
                                    pixelValue = temp.getPixel(ix, iy, c);
                                    break;
                                case BorderType::WRAP:
                                    ix = (ix + width_) % width_;
                                    iy = (iy + height_) % height_;
                                    pixelValue = temp.getPixel(ix, iy, c);
                                    break;
                                default:
                                    pixelValue = 0;
                                }
                            }
                            else
                            {
                                pixelValue = temp.getPixel(ix, iy, c);
                            }

                            sum += kernel[ky][kx] * pixelValue;
                        }
                    }

                    setPixel(x, y, util::clampFloat(sum), c);
                }
            }
        }
    }

    // ========== Common Filters / 常用滤波器 ==========

    void Image::gaussianBlur(int kernelSize, float sigma)
    {
        assert(kernelSize > 0 && kernelSize % 2 == 1 &&
               "Kernel size must be positive and odd / 卷积核大小必须为正奇数");

        auto kernel = util::makeGaussianKernel(kernelSize, sigma);
        convolve(kernel, BorderType::REPLICATE);
    }

    void Image::boxBlur(int kernelSize)
    {
        assert(kernelSize > 0 && kernelSize % 2 == 1 &&
               "Kernel size must be positive and odd / 卷积核大小必须为正奇数");

        auto kernel = util::makeBoxKernel(kernelSize);
        convolve(kernel, BorderType::REPLICATE);
    }

    void Image::medianFilter(int kernelSize)
    {
        assert(kernelSize > 0 && kernelSize % 2 == 1 &&
               "Kernel size must be positive and odd / 卷积核大小必须为正奇数");

        int kHalf = kernelSize / 2;
        Image temp(*this);

        std::vector<uint8_t> window;
        window.reserve(kernelSize * kernelSize);

        for (int y = 0; y < height_; ++y)
        {
            for (int x = 0; x < width_; ++x)
            {
                for (int c = 0; c < channels_; ++c)
                {
                    window.clear();

                    // Collect neighborhood values / 收集邻域值
                    for (int ky = -kHalf; ky <= kHalf; ++ky)
                    {
                        for (int kx = -kHalf; kx <= kHalf; ++kx)
                        {
                            int ix = std::max(0, std::min(width_ - 1, x + kx));
                            int iy = std::max(0, std::min(height_ - 1, y + ky));
                            window.push_back(temp.getPixel(ix, iy, c));
                        }
                    }

                    // Find median / 查找中值
                    std::nth_element(window.begin(), window.begin() + window.size() / 2, window.end());
                    setPixel(x, y, window[window.size() / 2], c);
                }
            }
        }
    }

    void Image::sharpen()
    {
        auto kernel = util::makeSharpenKernel();
        convolve(kernel, BorderType::REPLICATE);
    }

    // ========== Edge Detection / 边缘检测 ==========

    void Image::sobelEdge()
    {
        // Convert to grayscale if needed / 如需要则转换为灰度
        if (channels_ == 3)
        {
            toGray();
        }

        Image gradX(*this);
        Image gradY(*this);

        // Apply Sobel kernels / 应用 Sobel 卷积核
        auto kernelX = util::makeSobelKernel(true);
        auto kernelY = util::makeSobelKernel(false);

        gradX.convolve(kernelX, BorderType::REPLICATE);
        gradY.convolve(kernelY, BorderType::REPLICATE);

        // Compute gradient magnitude / 计算梯度幅值
        for (int y = 0; y < height_; ++y)
        {
            for (int x = 0; x < width_; ++x)
            {
                float gx = static_cast<float>(gradX.getPixel(x, y));
                float gy = static_cast<float>(gradY.getPixel(x, y));
                float magnitude = std::sqrt(gx * gx + gy * gy);
                setPixel(x, y, util::clampFloat(magnitude));
            }
        }
    }

    void Image::prewittEdge()
    {
        // Convert to grayscale if needed / 如需要则转换为灰度
        if (channels_ == 3)
        {
            toGray();
        }

        Image gradX(*this);
        Image gradY(*this);

        // Apply Prewitt kernels / 应用 Prewitt 卷积核
        auto kernelX = util::makePrewittKernel(true);
        auto kernelY = util::makePrewittKernel(false);

        gradX.convolve(kernelX, BorderType::REPLICATE);
        gradY.convolve(kernelY, BorderType::REPLICATE);

        // Compute gradient magnitude / 计算梯度幅值
        for (int y = 0; y < height_; ++y)
        {
            for (int x = 0; x < width_; ++x)
            {
                float gx = static_cast<float>(gradX.getPixel(x, y));
                float gy = static_cast<float>(gradY.getPixel(x, y));
                float magnitude = std::sqrt(gx * gx + gy * gy);
                setPixel(x, y, util::clampFloat(magnitude));
            }
        }
    }

    void Image::laplacianEdge()
    {
        // Convert to grayscale if needed / 如需要则转换为灰度
        if (channels_ == 3)
        {
            toGray();
        }

        auto kernel = util::makeLaplacianKernel();
        convolve(kernel, BorderType::REPLICATE);
    }

    void Image::cannyEdge(uint8_t lowThreshold, uint8_t highThreshold)
    {
        // Convert to grayscale if needed / 如需要则转换为灰度
        if (channels_ == 3)
        {
            toGray();
        }

        // Step 1: Gaussian blur to reduce noise / 步骤 1：高斯模糊以减少噪声
        gaussianBlur(5, 1.4f);

        // Step 2: Calculate gradients / 步骤 2：计算梯度
        Image gradX(*this);
        Image gradY(*this);

        auto kernelX = util::makeSobelKernel(true);
        auto kernelY = util::makeSobelKernel(false);

        gradX.convolve(kernelX, BorderType::REPLICATE);
        gradY.convolve(kernelY, BorderType::REPLICATE);

        // Calculate magnitude and direction / 计算幅值和方向
        std::vector<float> magnitude(width_ * height_);
        std::vector<float> direction(width_ * height_);

        for (int y = 0; y < height_; ++y)
        {
            for (int x = 0; x < width_; ++x)
            {
                float gx = static_cast<float>(gradX.getPixel(x, y));
                float gy = static_cast<float>(gradY.getPixel(x, y));
                int idx = y * width_ + x;
                magnitude[idx] = std::sqrt(gx * gx + gy * gy);
                direction[idx] = std::atan2(gy, gx);
            }
        }

        // Step 3: Non-maximum suppression / 步骤 3：非极大值抑制
        Image nms(width_, height_, 1);
        for (int y = 1; y < height_ - 1; ++y)
        {
            for (int x = 1; x < width_ - 1; ++x)
            {
                int idx = y * width_ + x;
                float mag = magnitude[idx];
                float angle = direction[idx] * 180.0f / PI; // Convert to degrees / 转换为度

                // Normalize angle to [0, 180) / 将角度归一化到 [0, 180)
                if (angle < 0)
                    angle += 180.0f;

                float mag1, mag2;

                // Check neighbors along gradient direction / 沿梯度方向检查邻居
                if ((angle >= 0 && angle < 22.5) || (angle >= 157.5 && angle < 180))
                { // Because of symmetry, we only need to check two directions / 因为对称性，我们只需要检查两个方向
                    mag1 = magnitude[y * width_ + x + 1];
                    mag2 = magnitude[y * width_ + x - 1];
                }
                else if (angle >= 22.5 && angle < 67.5)
                {
                    mag1 = magnitude[(y + 1) * width_ + x - 1];
                    mag2 = magnitude[(y - 1) * width_ + x + 1];
                }
                else if (angle >= 67.5 && angle < 112.5)
                {
                    mag1 = magnitude[(y + 1) * width_ + x];
                    mag2 = magnitude[(y - 1) * width_ + x];
                }
                else
                {
                    mag1 = magnitude[(y + 1) * width_ + x + 1];
                    mag2 = magnitude[(y - 1) * width_ + x - 1];
                }

                if (mag >= mag1 && mag >= mag2)
                {
                    nms.setPixel(x, y, util::clampFloat(mag));
                }
                else
                {
                    nms.setPixel(x, y, 0);
                }
            }
        }

        // Step 4: Double threshold and edge tracking / 步骤 4：双阈值和边缘追踪
        for (int y = 0; y < height_; ++y)
        {
            for (int x = 0; x < width_; ++x)
            {
                uint8_t val = nms.getPixel(x, y);
                if (val >= highThreshold)
                {
                    setPixel(x, y, 255);
                }
                else if (val >= lowThreshold)
                {
                    setPixel(x, y, 128); // Weak edge / 弱边缘
                }
                else
                {
                    setPixel(x, y, 0);
                }
            }
        }

        // Edge tracking by hysteresis / 通过滞后进行边缘追踪
        bool changed = true;
        while (changed)
        {
            changed = false;
            for (int y = 1; y < height_ - 1; ++y)
            {
                for (int x = 1; x < width_ - 1; ++x)
                {
                    if (getPixel(x, y) == 128)
                    {
                        // Check if connected to strong edge / 检查是否连接到强边缘
                        bool hasStrongNeighbor = false;
                        for (int dy = -1; dy <= 1; ++dy)
                        {
                            for (int dx = -1; dx <= 1; ++dx)
                            {
                                if (getPixel(x + dx, y + dy) == 255)
                                {
                                    hasStrongNeighbor = true;
                                    break;
                                }
                            }
                            if (hasStrongNeighbor)
                                break;
                        }

                        if (hasStrongNeighbor)
                        {
                            setPixel(x, y, 255);
                            changed = true;
                        }
                    }
                }
            }
        }

        // Remove weak edges / 移除弱边缘
        for (int y = 0; y < height_; ++y)
        {
            for (int x = 0; x < width_; ++x)
            {
                if (getPixel(x, y) == 128)
                {
                    setPixel(x, y, 0);
                }
            }
        }
    }

    // ========== Morphological Operations / 形态学操作 ==========

    void Image::erode(int kernelSize)
    {
        assert(kernelSize > 0 && kernelSize % 2 == 1 &&
               "Kernel size must be positive and odd / 卷积核大小必须为正奇数");

        int kHalf = kernelSize / 2;
        Image temp(*this);

        for (int y = 0; y < height_; ++y)
        {
            for (int x = 0; x < width_; ++x)
            {
                for (int c = 0; c < channels_; ++c)
                {
                    uint8_t minVal = 255;

                    // Find minimum in neighborhood / 在邻域中查找最小值
                    for (int ky = -kHalf; ky <= kHalf; ++ky)
                    {
                        for (int kx = -kHalf; kx <= kHalf; ++kx)
                        {
                            int ix = std::max(0, std::min(width_ - 1, x + kx));
                            int iy = std::max(0, std::min(height_ - 1, y + ky));
                            minVal = std::min(minVal, temp.getPixel(ix, iy, c));
                        }
                    }

                    setPixel(x, y, minVal, c);
                }
            }
        }
    }

    void Image::dilate(int kernelSize)
    {
        assert(kernelSize > 0 && kernelSize % 2 == 1 &&
               "Kernel size must be positive and odd / 卷积核大小必须为正奇数");

        int kHalf = kernelSize / 2;
        Image temp(*this);

        for (int y = 0; y < height_; ++y)
        {
            for (int x = 0; x < width_; ++x)
            {
                for (int c = 0; c < channels_; ++c)
                {
                    uint8_t maxVal = 0;

                    // Find maximum in neighborhood / 在邻域中查找最大值
                    for (int ky = -kHalf; ky <= kHalf; ++ky)
                    {
                        for (int kx = -kHalf; kx <= kHalf; ++kx)
                        {
                            int ix = std::max(0, std::min(width_ - 1, x + kx));
                            int iy = std::max(0, std::min(height_ - 1, y + ky));
                            maxVal = std::max(maxVal, temp.getPixel(ix, iy, c));
                        }
                    }

                    setPixel(x, y, maxVal, c);
                }
            }
        }
    }

    void Image::morphOpen(int kernelSize)
    {
        erode(kernelSize);
        dilate(kernelSize);
    }

    void Image::morphClose(int kernelSize)
    {
        dilate(kernelSize);
        erode(kernelSize);
    }

} // namespace liteimage
