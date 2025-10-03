/**
 * @file Util.cpp
 * @brief Implementation of utility functions
 *        实用工具函数的实现
 */

#include "liteimage/Util.h"
#include <cmath>
#include <iostream>
#include <algorithm>
#include <fstream>

namespace liteimage
{
    namespace util
    {

        // ========== Kernel Generation / 卷积核生成 ==========

        std::vector<std::vector<float>> makeGaussianKernel(int size, float sigma)
        {
            int half = size / 2;
            std::vector<std::vector<float>> kernel(size, std::vector<float>(size));

            float sum = 0.0f;
            float s2 = 2.0f * sigma * sigma;

            // Generate Gaussian values / 生成高斯值
            for (int y = -half; y <= half; ++y)
            {
                for (int x = -half; x <= half; ++x)
                {
                    float r2 = x * x + y * y;
                    float value = std::exp(-r2 / s2) / (PI * s2);
                    kernel[y + half][x + half] = value;
                    sum += value;
                }
            }

            // Normalize / 归一化
            for (int y = 0; y < size; ++y)
            {
                for (int x = 0; x < size; ++x)
                {
                    kernel[y][x] /= sum;
                }
            }

            return kernel;
        }

        std::vector<std::vector<float>> makeBoxKernel(int size)
        {
            float value = 1.0f / (size * size);
            return std::vector<std::vector<float>>(size, std::vector<float>(size, value));
        }

        std::vector<std::vector<float>> makeSobelKernel(bool horizontal)
        {
            if (horizontal)
            {
                // Horizontal Sobel (Gx) / 水平 Sobel (Gx)
                return {
                    {-1, 0, 1},
                    {-2, 0, 2},
                    {-1, 0, 1}
                };
            }
            else
            {
                // Vertical Sobel (Gy) / 垂直 Sobel (Gy)
                return {
                    {-1, -2, -1},
                    { 0,  0,  0},
                    { 1,  2,  1}
                };
            }
        }

        std::vector<std::vector<float>> makePrewittKernel(bool horizontal)
        {
            if (horizontal)
            {
                // Horizontal Prewitt (Gx) / 水平 Prewitt (Gx)
                return {
                    {-1, 0, 1},
                    {-1, 0, 1},
                    {-1, 0, 1}
                };
            }
            else
            {
                // Vertical Prewitt (Gy) / 垂直 Prewitt (Gy)
                return {
                    {-1, -1, -1},
                    { 0,  0,  0},
                    { 1,  1,  1}
                };
            }
        }

        std::vector<std::vector<float>> makeLaplacianKernel()
        {
            // Common 3x3 Laplacian kernel / 常用 3x3 拉普拉斯卷积核
            return {
                {0,  1, 0},
                {1, -4, 1},
                {0,  1, 0}
            };
        }

        std::vector<std::vector<float>> makeSharpenKernel()
        {
            // Common sharpening kernel / 常用锐化卷积核
            return {
                { 0, -1,  0},
                {-1,  5, -1},
                { 0, -1,  0}
            };
        }

        // ========== Matrix Generation / 矩阵生成 ==========

        std::vector<std::vector<float>> makeRotationMatrix(float angle, float centerX, float centerY)
        {
            float rad = degToRad(angle);
            float cosA = std::cos(rad);
            float sinA = std::sin(rad);
            float tx = centerX - centerX * cosA + centerY * sinA;
            float ty = centerY - centerX * sinA - centerY * cosA;

            // Rotation matrix with translation / 带平移的旋转矩阵
            // [cos -sin tx]
            // [sin  cos ty]
            // [ 0    0   1]
            return {
                {cosA, -sinA, tx},
                {sinA,  cosA, ty},
                {   0,     0,  1}
            };
        }

        std::vector<std::vector<float>> makeScalingMatrix(float scaleX, float scaleY)
        {
            // Scaling matrix / 缩放矩阵
            return {
                {scaleX,      0, 0},
                {     0, scaleY, 0},
                {     0,      0, 1}
            };
        }

        std::vector<std::vector<float>> makeTranslationMatrix(float tx, float ty)
        {
            // Translation matrix / 平移矩阵
            return {
                {1, 0, tx},
                {0, 1, ty},
                {0, 0,  1}
            };
        }

        // ========== File Utilities / 文件工具 ==========

        std::string getFileExtension(const std::string &filename)
        {
            size_t dotPos = filename.find_last_of('.');
            if (dotPos == std::string::npos || dotPos == filename.length() - 1)
            {
                return "";
            }

            std::string ext = filename.substr(dotPos + 1);

            // Convert to lowercase / 转换为小写
            std::transform(ext.begin(), ext.end(), ext.begin(),
                           [](unsigned char c)
                           { return std::tolower(c); });

            return ext;
        }

        bool fileExists(const std::string &filename)
        {
            std::ifstream file(filename);
            return file.good();
        }

        // ========== Debug Utilities / 调试工具 ==========

        void printKernel(const std::vector<std::vector<float>> &kernel, const std::string &name)
        {
            std::cout << "=== " << name << " ===" << std::endl;
            std::cout << "=== " << name << " ===" << std::endl;

            for (const auto &row : kernel)
            {
                for (float value : row)
                {
                    std::cout << value << "\t";
                }
                std::cout << std::endl;
            }
            std::cout << std::endl;
        }

        void printHistogram(const std::vector<int> &hist, const std::string &name)
        {
            std::cout << "=== " << name << " ===" << std::endl;
            std::cout << "=== " << name << " ===" << std::endl;

            int maxCount = *std::max_element(hist.begin(), hist.end());
            int scale = std::max(1, maxCount / 50); // Scale to fit in terminal / 缩放以适应终端

            for (size_t i = 0; i < hist.size(); ++i)
            {
                if (hist[i] > 0)
                {
                    std::cout << i << ": ";
                    int bars = hist[i] / scale;
                    for (int j = 0; j < bars; ++j)
                    {
                        std::cout << "█";
                    }
                    std::cout << " (" << hist[i] << ")" << std::endl;
                }
            }
            std::cout << std::endl;
        }

    } // namespace util
} // namespace liteimage
