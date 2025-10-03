/**
 * @file Util.h
 * @brief Utility functions for image processing
 *        图像处理的实用工具函数
 */

#ifndef LITEIMAGE_UTIL_H
#define LITEIMAGE_UTIL_H

#include <vector>
#include <string>
#include <cstdint>

static const float PI = 3.14159265358979323846f;

namespace liteimage {
namespace util {

/**
 * @brief Create a Gaussian kernel for blurring / 创建用于模糊的高斯卷积核
 * @param size Kernel size (must be odd) / 卷积核大小（必须为奇数）
 * @param sigma Standard deviation of Gaussian distribution / 高斯分布的标准差
 * @return 2D Gaussian kernel / 二维高斯卷积核
 * @details The kernel is normalized so that sum of all elements equals 1
 *          卷积核已归一化，使所有元素之和等于 1
 */
std::vector<std::vector<float>> makeGaussianKernel(int size, float sigma);

/**
 * @brief Create a box (mean) kernel / 创建盒式（均值）卷积核
 * @param size Kernel size / 卷积核大小
 * @return 2D box kernel with all elements = 1/size^2 / 所有元素为 1/size^2 的二维盒式卷积核
 */
std::vector<std::vector<float>> makeBoxKernel(int size);

/**
 * @brief Create a Sobel kernel for gradient detection / 创建用于梯度检测的 Sobel 卷积核
 * @param horizontal true for horizontal gradient, false for vertical
 *                   true 表示水平梯度，false 表示垂直梯度
 * @return 3x3 Sobel kernel / 3x3 Sobel 卷积核
 */
std::vector<std::vector<float>> makeSobelKernel(bool horizontal);

/**
 * @brief Create a Prewitt kernel for edge detection / 创建用于边缘检测的 Prewitt 卷积核
 * @param horizontal true for horizontal gradient, false for vertical
 *                   true 表示水平梯度，false 表示垂直梯度
 * @return 3x3 Prewitt kernel / 3x3 Prewitt 卷积核
 */
std::vector<std::vector<float>> makePrewittKernel(bool horizontal);

/**
 * @brief Create a Laplacian kernel for edge detection / 创建用于边缘检测的拉普拉斯卷积核
 * @return 3x3 Laplacian kernel / 3x3 拉普拉斯卷积核
 */
std::vector<std::vector<float>> makeLaplacianKernel();

/**
 * @brief Create a sharpening kernel / 创建锐化卷积核
 * @return 3x3 sharpening kernel / 3x3 锐化卷积核
 */
std::vector<std::vector<float>> makeSharpenKernel();

/**
 * @brief Create a rotation matrix / 创建旋转矩阵
 * @param angle Rotation angle in degrees / 旋转角度（度）
 * @param centerX Rotation center X coordinate / 旋转中心 X 坐标
 * @param centerY Rotation center Y coordinate / 旋转中心 Y 坐标
 * @return 3x3 rotation matrix / 3x3 旋转矩阵
 */
std::vector<std::vector<float>> makeRotationMatrix(float angle, float centerX, float centerY);

/**
 * @brief Create a scaling matrix / 创建缩放矩阵
 * @param scaleX Horizontal scaling factor / 水平缩放因子
 * @param scaleY Vertical scaling factor / 垂直缩放因子
 * @return 3x3 scaling matrix / 3x3 缩放矩阵
 */
std::vector<std::vector<float>> makeScalingMatrix(float scaleX, float scaleY);

/**
 * @brief Create a translation matrix / 创建平移矩阵
 * @param tx Horizontal translation / 水平平移量
 * @param ty Vertical translation / 垂直平移量
 * @return 3x3 translation matrix / 3x3 平移矩阵
 */
std::vector<std::vector<float>> makeTranslationMatrix(float tx, float ty);

/**
 * @brief Clamp value to range [0, 255] / 将值限制在 [0, 255] 范围内
 * @param value Input value / 输入值
 * @return Clamped value / 限制后的值
 */
inline uint8_t clamp(int value) {
    if (value < 0) return 0;
    if (value > 255) return 255;
    return static_cast<uint8_t>(value);
}

/**
 * @brief Clamp float value to range [0.0, 255.0] and convert to uint8_t
 *        将浮点值限制在 [0.0, 255.0] 范围内并转换为 uint8_t
 * @param value Input value / 输入值
 * @return Clamped value / 限制后的值
 */
inline uint8_t clampFloat(float value) {
    if (value < 0.0f) return 0;
    if (value > 255.0f) return 255;
    return static_cast<uint8_t>(value + 0.5f); // Round to nearest
}

/**
 * @brief Get file extension from filename / 从文件名获取扩展名
 * @param filename Input filename / 输入文件名
 * @return Extension in lowercase (without dot) / 小写扩展名（不含点）
 */
std::string getFileExtension(const std::string& filename);

/**
 * @brief Check if file exists / 检查文件是否存在
 * @param filename Path to file / 文件路径
 * @return true if exists, false otherwise / 存在返回 true，否则返回 false
 */
bool fileExists(const std::string& filename);

/**
 * @brief Convert degrees to radians / 将角度转换为弧度
 * @param degrees Angle in degrees / 角度（度）
 * @return Angle in radians / 角度（弧度）
 */
inline float degToRad(float degrees) {
    return degrees * PI / 180.0f;
}

/**
 * @brief Convert radians to degrees / 将弧度转换为角度
 * @param radians Angle in radians / 角度（弧度）
 * @return Angle in degrees / 角度（度）
 */
inline float radToDeg(float radians) {
    return radians * 180.0f / PI;
}

/**
 * @brief Print kernel for debugging / 打印卷积核用于调试
 * @param kernel 2D kernel / 二维卷积核
 * @param name Kernel name for display / 用于显示的卷积核名称
 */
void printKernel(const std::vector<std::vector<float>>& kernel, const std::string& name = "Kernel");

/**
 * @brief Print histogram for debugging / 打印直方图用于调试
 * @param hist Histogram data / 直方图数据
 * @param name Histogram name for display / 用于显示的直方图名称
 */
void printHistogram(const std::vector<int>& hist, const std::string& name = "Histogram");

} // namespace util
} // namespace liteimage

#endif // LITEIMAGE_UTIL_H
