/**
 * @file ImageTransform.cpp
 * @brief Implementation of geometric transformation operations
 *        几何变换操作的实现
 */

#include "liteimage/Image.h"
#include "liteimage/Util.h"
#include <cmath>
#include <cassert>
#include <algorithm>

namespace liteimage
{

    // ========== Affine Transformation / 仿射变换 ==========

    void Image::affineTransform(const std::vector<std::vector<float>> &matrix)
    {
        assert(!matrix.empty() && "Transformation matrix cannot be empty / 变换矩阵不能为空");
        assert((matrix.size() == 2 || matrix.size() == 3) &&
               "Matrix must be 2x3 or 3x3 / 矩阵必须是 2x3 或 3x3");

        // Extract transformation matrix elements / 提取变换矩阵元素
        float a = matrix[0][0];
        float b = matrix[0][1];
        float tx = (matrix[0].size() > 2) ? matrix[0][2] : 0;
        float c = matrix[1][0];
        float d = matrix[1][1];
        float ty = (matrix[1].size() > 2) ? matrix[1][2] : 0;

        Image temp(*this);

        // Clear current image / 清空当前图像
        for (int i = 0; i < width_ * height_ * channels_; ++i)
        {
            data_[i] = 0;
        }

        // Apply transformation / 应用变换
        for (int y = 0; y < height_; ++y)
        {
            for (int x = 0; x < width_; ++x)
            {
                // Apply transformation / 应用变换
                float newX = a * x + b * y + tx;
                float newY = c * x + d * y + ty;

                int ix = static_cast<int>(newX + 0.5f);
                int iy = static_cast<int>(newY + 0.5f);

                // Check bounds / 检查边界
                if (ix >= 0 && ix < width_ && iy >= 0 && iy < height_)
                {
                    for (int ch = 0; ch < channels_; ++ch)
                    {
                        setPixel(ix, iy, temp.getPixel(x, y, ch), ch);
                    }
                }
            }
        }
    }

    // ========== Resize / 调整大小 ==========

    void Image::resize(int newWidth, int newHeight, bool bilinear)
    {
        assert(newWidth > 0 && newHeight > 0 && "New dimensions must be positive / 新尺寸必须为正数");

        Image result(newWidth, newHeight, channels_);

        float xRatio = static_cast<float>(width_) / newWidth;
        float yRatio = static_cast<float>(height_) / newHeight;

        for (int y = 0; y < newHeight; ++y)
        {
            for (int x = 0; x < newWidth; ++x)
            {
                float srcX = x * xRatio;
                float srcY = y * yRatio;

                for (int c = 0; c < channels_; ++c)
                {
                    uint8_t value;

                    if (bilinear)
                    {
                        // Bilinear interpolation / 双线性插值
                        int x1 = static_cast<int>(srcX);
                        int y1 = static_cast<int>(srcY);
                        int x2 = std::min(x1 + 1, width_ - 1);
                        int y2 = std::min(y1 + 1, height_ - 1);

                        float dx = srcX - x1;
                        float dy = srcY - y1;

                        float v11 = getPixel(x1, y1, c);
                        float v12 = getPixel(x1, y2, c);
                        float v21 = getPixel(x2, y1, c);
                        float v22 = getPixel(x2, y2, c);

                        float v1 = v11 * (1 - dx) + v21 * dx;
                        float v2 = v12 * (1 - dx) + v22 * dx;
                        float v = v1 * (1 - dy) + v2 * dy;

                        value = util::clampFloat(v);
                    }
                    else
                    {
                        // Nearest neighbor / 最近邻
                        int ix = static_cast<int>(srcX + 0.5f);
                        int iy = static_cast<int>(srcY + 0.5f);
                        ix = std::max(0, std::min(width_ - 1, ix));
                        iy = std::max(0, std::min(height_ - 1, iy));
                        value = getPixel(ix, iy, c);
                    }

                    result.setPixel(x, y, value, c);
                }
            }
        }

        *this = std::move(result);
    }

    // ========== Rotation / 旋转 ==========

    void Image::rotate(float angle, float centerX, float centerY)
    {
        // Use image center if not specified / 如未指定则使用图像中心
        if (centerX < 0)
            centerX = width_ / 2.0f;
        if (centerY < 0)
            centerY = height_ / 2.0f;

        float rad = util::degToRad(angle);
        float cosA = std::cos(rad);
        float sinA = std::sin(rad);

        Image temp(*this);

        // Clear current image / 清空当前图像
        for (int i = 0; i < width_ * height_ * channels_; ++i)
        {
            data_[i] = 0;
        }

        // Rotate around center / 围绕中心旋转
        for (int y = 0; y < height_; ++y)
        {
            for (int x = 0; x < width_; ++x)
            {
                // Translate to origin / 平移到原点
                float dx = x - centerX;
                float dy = y - centerY;

                // Rotate / 旋转
                float newDx = dx * cosA - dy * sinA;
                float newDy = dx * sinA + dy * cosA;

                // Translate back / 平移回去
                float newX = newDx + centerX;
                float newY = newDy + centerY;

                int ix = static_cast<int>(newX + 0.5f);
                int iy = static_cast<int>(newY + 0.5f);

                // Check bounds / 检查边界
                if (ix >= 0 && ix < width_ && iy >= 0 && iy < height_)
                {
                    for (int c = 0; c < channels_; ++c)
                    {
                        setPixel(ix, iy, temp.getPixel(x, y, c), c);
                    }
                }
            }
        }
    }

} // namespace liteimage
