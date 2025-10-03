/**
 * @file Image.h
 * @brief Image class definition for digital image processing
 *        数字图像处理的图像类定义
 * 
 * @details This file defines the core Image class for educational purposes,
 *          providing basic image manipulation, filtering, and transformation operations.
 *          本文件定义了用于教学目的的核心 Image 类，
 *          提供基础的图像操作、滤波和变换功能。
 */

#ifndef LITEIMAGE_IMAGE_H
#define LITEIMAGE_IMAGE_H

#include <cstdint>
#include <string>
#include <vector>
#include <memory>

namespace liteimage {

/**
 * @class Image
 * @brief Core image class supporting grayscale and RGB images
 *        核心图像类，支持灰度图和 RGB 彩色图像
 * 
 * @details Memory layout is contiguous, similar to OpenCV Mat for easy migration.
 *          内存布局连续，类似 OpenCV Mat，便于后续迁移。
 *          Supports 1-channel (grayscale) and 3-channel (RGB) images.
 *          支持单通道（灰度）和三通道（RGB）图像。
 */
class Image {
public:
    // ========== Constructors and Destructor / 构造函数与析构函数 ==========
    
    /**
     * @brief Default constructor / 默认构造函数
     */
    Image();
    
    /**
     * @brief Constructor with dimensions / 指定尺寸的构造函数
     * @param width Image width in pixels / 图像宽度（像素）
     * @param height Image height in pixels / 图像高度（像素）
     * @param channels Number of channels (1 for grayscale, 3 for RGB) / 通道数（1表示灰度，3表示RGB）
     */
    Image(int width, int height, int channels = 1);
    
    /**
     * @brief Copy constructor / 拷贝构造函数
     * @param other Source image to copy from / 要拷贝的源图像
     */
    Image(const Image& other);
    
    /**
     * @brief Move constructor / 移动构造函数
     * @param other Source image to move from / 要移动的源图像
     */
    Image(Image&& other) noexcept;
    
    /**
     * @brief Copy assignment operator / 拷贝赋值运算符
     * @param other Source image to copy from / 要拷贝的源图像
     * @return Reference to this image / 返回当前图像的引用
     */
    Image& operator=(const Image& other);
    
    /**
     * @brief Move assignment operator / 移动赋值运算符
     * @param other Source image to move from / 要移动的源图像
     * @return Reference to this image / 返回当前图像的引用
     */
    Image& operator=(Image&& other) noexcept;
    
    /**
     * @brief Destructor / 析构函数
     */
    ~Image();

    // ========== Basic Properties / 基本属性 ==========
    
    /**
     * @brief Get image width / 获取图像宽度
     * @return Width in pixels / 宽度（像素）
     */
    int getWidth() const;
    
    /**
     * @brief Get image height / 获取图像高度
     * @return Height in pixels / 高度（像素）
     */
    int getHeight() const;
    
    /**
     * @brief Get number of channels / 获取通道数
     * @return Number of channels (1 or 3) / 通道数（1或3）
     */
    int getChannels() const;
    
    /**
     * @brief Check if image is empty / 检查图像是否为空
     * @return true if empty, false otherwise / 为空返回 true，否则返回 false
     */
    bool isEmpty() const;
    
    /**
     * @brief Get total number of pixels / 获取总像素数
     * @return Total pixels (width * height) / 总像素数（宽度 * 高度）
     */
    int getTotalPixels() const;

    // ========== Pixel Access / 像素访问 ==========
    
    /**
     * @brief Get pixel value at specified position / 获取指定位置的像素值
     * @param x X coordinate (column) / X 坐标（列）
     * @param y Y coordinate (row) / Y 坐标（行）
     * @param c Channel index (0 for grayscale, 0-2 for RGB) / 通道索引（灰度为0，RGB为0-2）
     * @return Pixel value (0-255) / 像素值（0-255）
     */
    uint8_t getPixel(int x, int y, int c = 0) const;
    
    /**
     * @brief Set pixel value at specified position / 设置指定位置的像素值
     * @param x X coordinate (column) / X 坐标（列）
     * @param y Y coordinate (row) / Y 坐标（行）
     * @param value Pixel value to set (0-255) / 要设置的像素值（0-255）
     * @param c Channel index (0 for grayscale, 0-2 for RGB) / 通道索引（灰度为0，RGB为0-2）
     */
    void setPixel(int x, int y, uint8_t value, int c = 0);
    
    /**
     * @brief Get pointer to raw data / 获取原始数据指针
     * @return Pointer to internal data buffer / 指向内部数据缓冲区的指针
     */
    uint8_t* getData();
    
    /**
     * @brief Get const pointer to raw data / 获取原始数据常量指针
     * @return Const pointer to internal data buffer / 指向内部数据缓冲区的常量指针
     */
    const uint8_t* getData() const;

    // ========== File I/O / 文件输入输出 ==========
    
    /**
     * @brief Load image from file (auto-detect format) / 从文件加载图像（自动检测格式）
     * @param filename Path to image file / 图像文件路径
     * @return true on success, false on failure / 成功返回 true，失败返回 false
     * @details Supports BMP, JPG, JPEG, PNG formats. Format is auto-detected from file header.
     *          支持 BMP、JPG、JPEG、PNG 格式。从文件头自动检测格式。
     */
    bool load(const std::string& filename);
    
    /**
     * @brief Load BMP image from file / 从文件加载 BMP 图像
     * @param filename Path to BMP file / BMP 文件路径
     * @return true on success, false on failure / 成功返回 true，失败返回 false
     */
    bool loadBMP(const std::string& filename);
    
    /**
     * @brief Load JPEG image from file / 从文件加载 JPEG 图像
     * @param filename Path to JPEG file / JPEG 文件路径
     * @return true on success, false on failure / 成功返回 true，失败返回 false
     */
    bool loadJPEG(const std::string& filename);
    
    /**
     * @brief Load PNG image from file / 从文件加载 PNG 图像
     * @param filename Path to PNG file / PNG 文件路径
     * @return true on success, false on failure / 成功返回 true，失败返回 false
     */
    bool loadPNG(const std::string& filename);
    
    /**
     * @brief Save image to file (auto-detect format from extension) / 保存图像到文件（从扩展名自动检测格式）
     * @param filename Path to output file / 输出文件路径
     * @return true on success, false on failure / 成功返回 true，失败返回 false
     */
    bool save(const std::string& filename) const;
    
    /**
     * @brief Save image as BMP file / 将图像保存为 BMP 文件
     * @param filename Path to output BMP file / 输出 BMP 文件路径
     * @return true on success, false on failure / 成功返回 true，失败返回 false
     */
    bool saveBMP(const std::string& filename) const;
    
    /**
     * @brief Save image as JPEG file / 将图像保存为 JPEG 文件
     * @param filename Path to output JPEG file / 输出 JPEG 文件路径
     * @param quality JPEG quality (1-100) / JPEG 质量（1-100）
     * @return true on success, false on failure / 成功返回 true，失败返回 false
     */
    bool saveJPEG(const std::string& filename, int quality = 90) const;
    
    /**
     * @brief Save image as PNG file / 将图像保存为 PNG 文件
     * @param filename Path to output PNG file / 输出 PNG 文件路径
     * @return true on success, false on failure / 成功返回 true，失败返回 false
     */
    bool savePNG(const std::string& filename) const;

    // ========== Channel Operations / 通道操作 ==========
    
    /**
     * @brief Convert RGB image to grayscale / 将 RGB 图像转换为灰度图
     * @details Uses weighted average: Gray = 0.299*R + 0.587*G + 0.114*B
     *          使用加权平均：灰度 = 0.299*R + 0.587*G + 0.114*B
     */
    void toGray();
    
    /**
     * @brief Split multi-channel image into separate single-channel images
     *        将多通道图像分离为单独的单通道图像
     * @param channels Output vector of single-channel images / 输出的单通道图像向量
     */
    void split(std::vector<Image>& channels) const;
    
    /**
     * @brief Merge multiple single-channel images into one multi-channel image
     *        合并多个单通道图像为一个多通道图像
     * @param channels Input vector of single-channel images / 输入的单通道图像向量
     * @return Merged multi-channel image / 合并后的多通道图像
     */
    static Image merge(const std::vector<Image>& channels);

    // ========== Point Operations / 点操作 ==========
    
    /**
     * @brief Invert image colors (negative) / 反转图像颜色（负片效果）
     * @details For each pixel: output = 255 - input
     *          对每个像素：输出 = 255 - 输入
     */
    void invert();
    
    /**
     * @brief Normalize image to full range [0, 255] / 归一化图像到全范围 [0, 255]
     * @details Stretches pixel values from [min, max] to [0, 255]
     *          将像素值从 [min, max] 拉伸到 [0, 255]
     */
    void normalize();
    
    /**
     * @brief Apply threshold to create binary image / 应用阈值创建二值图像
     * @param threshold Threshold value (0-255) / 阈值（0-255）
     * @details Pixels >= threshold become 255, others become 0
     *          像素值 >= 阈值变为 255，其他变为 0
     */
    void threshold(uint8_t threshold);
    
    /**
     * @brief Adjust brightness / 调整亮度
     * @param delta Brightness adjustment (-255 to 255) / 亮度调整量（-255 到 255）
     */
    void adjustBrightness(int delta);
    
    /**
     * @brief Adjust contrast / 调整对比度
     * @param factor Contrast factor (0.0 = gray, 1.0 = original, >1.0 = increased)
     *               对比度因子（0.0 = 灰色，1.0 = 原始，>1.0 = 增强）
     */
    void adjustContrast(float factor);

    // ========== Histogram / 直方图 ==========
    
    /**
     * @brief Get histogram of image / 获取图像直方图
     * @param hist Output histogram (256 bins for each channel) / 输出直方图（每通道256个bin）
     * @details For multi-channel images, histograms are concatenated
     *          对于多通道图像，直方图会连接在一起
     */
    void getHistogram(std::vector<int>& hist) const;
    
    /**
     * @brief Equalize histogram / 直方图均衡化
     * @details Enhances contrast by redistributing pixel intensities
     *          通过重新分配像素强度来增强对比度
     */
    void equalizeHistogram();

    // ========== Filtering and Convolution / 滤波与卷积 ==========
    
    /**
     * @enum BorderType
     * @brief Border extrapolation methods / 边界扩展方法
     */
    enum class BorderType {
        CONSTANT,  ///< Fill with constant value (zero) / 用常数值填充（零）
        REPLICATE, ///< Replicate edge pixels / 复制边缘像素
        REFLECT,   ///< Reflect pixels at border / 在边界处反射像素
        WRAP       ///< Wrap around to opposite edge / 环绕到对侧边缘
    };
    
    /**
     * @brief Apply convolution with custom kernel / 应用自定义卷积核
     * @param kernel 2D convolution kernel / 二维卷积核
     * @param borderType Border handling method / 边界处理方法
     * @details Kernel should be square and have odd dimensions (3x3, 5x5, etc.)
     *          卷积核应为方阵且维度为奇数（3x3、5x5 等）
     */
    void convolve(const std::vector<std::vector<float>>& kernel,
                  BorderType borderType = BorderType::REPLICATE);
    
    /**
     * @brief Apply Gaussian blur / 应用高斯模糊
     * @param kernelSize Kernel size (must be odd) / 卷积核大小（必须为奇数）
     * @param sigma Standard deviation of Gaussian / 高斯标准差
     */
    void gaussianBlur(int kernelSize, float sigma);
    
    /**
     * @brief Apply box blur (mean filter) / 应用盒式模糊（均值滤波）
     * @param kernelSize Kernel size (must be odd) / 卷积核大小（必须为奇数）
     */
    void boxBlur(int kernelSize);
    
    /**
     * @brief Apply median filter / 应用中值滤波
     * @param kernelSize Kernel size (must be odd) / 卷积核大小（必须为奇数）
     */
    void medianFilter(int kernelSize);
    
    /**
     * @brief Apply sharpening filter / 应用锐化滤波器
     */
    void sharpen();

    // ========== Edge Detection / 边缘检测 ==========
    
    /**
     * @brief Sobel edge detection / Sobel 边缘检测
     * @details Computes gradient magnitude using Sobel operators
     *          使用 Sobel 算子计算梯度幅值
     */
    void sobelEdge();
    
    /**
     * @brief Prewitt edge detection / Prewitt 边缘检测
     */
    void prewittEdge();
    
    /**
     * @brief Laplacian edge detection / 拉普拉斯边缘检测
     */
    void laplacianEdge();
    
    /**
     * @brief Canny edge detection / Canny 边缘检测
     * @param lowThreshold Low threshold for hysteresis / 滞后的低阈值
     * @param highThreshold High threshold for hysteresis / 滞后的高阈值
     */
    void cannyEdge(uint8_t lowThreshold, uint8_t highThreshold);

    // ========== Geometric Transformations / 几何变换 ==========
    
    /**
     * @brief Apply affine transformation / 应用仿射变换
     * @param matrix 2x3 or 3x3 transformation matrix / 2x3 或 3x3 变换矩阵
     * @details Matrix format: [a b tx; c d ty] or with homogeneous coordinates
     *          矩阵格式：[a b tx; c d ty] 或使用齐次坐标
     */
    void affineTransform(const std::vector<std::vector<float>>& matrix);
    
    /**
     * @brief Resize image / 调整图像大小
     * @param newWidth New width / 新宽度
     * @param newHeight New height / 新高度
     * @param interpolation Interpolation method / 插值方法
     */
    void resize(int newWidth, int newHeight, bool bilinear = true);
    
    /**
     * @brief Rotate image / 旋转图像
     * @param angle Rotation angle in degrees (positive = counter-clockwise)
     *              旋转角度（度）（正数 = 逆时针）
     * @param centerX Rotation center X coordinate / 旋转中心 X 坐标
     * @param centerY Rotation center Y coordinate / 旋转中心 Y 坐标
     */
    void rotate(float angle, float centerX = -1, float centerY = -1);
    
    /**
     * @brief Flip image / 翻转图像
     * @param horizontal Flip horizontally if true / 为 true 时水平翻转
     * @param vertical Flip vertically if true / 为 true 时垂直翻转
     */
    void flip(bool horizontal, bool vertical);
    
    /**
     * @brief Crop image / 裁剪图像
     * @param x Starting X coordinate / 起始 X 坐标
     * @param y Starting Y coordinate / 起始 Y 坐标
     * @param width Crop width / 裁剪宽度
     * @param height Crop height / 裁剪高度
     * @return Cropped image / 裁剪后的图像
     */
    Image crop(int x, int y, int width, int height) const;

    // ========== Morphological Operations / 形态学操作 ==========
    
    /**
     * @brief Morphological erosion / 形态学腐蚀
     * @param kernelSize Structuring element size / 结构元素大小
     */
    void erode(int kernelSize = 3);
    
    /**
     * @brief Morphological dilation / 形态学膨胀
     * @param kernelSize Structuring element size / 结构元素大小
     */
    void dilate(int kernelSize = 3);
    
    /**
     * @brief Morphological opening (erosion followed by dilation)
     *        形态学开运算（先腐蚀后膨胀）
     * @param kernelSize Structuring element size / 结构元素大小
     */
    void morphOpen(int kernelSize = 3);
    
    /**
     * @brief Morphological closing (dilation followed by erosion)
     *        形态学闭运算（先膨胀后腐蚀）
     * @param kernelSize Structuring element size / 结构元素大小
     */
    void morphClose(int kernelSize = 3);

private:
    int width_;      ///< Image width / 图像宽度
    int height_;     ///< Image height / 图像高度
    int channels_;   ///< Number of channels / 通道数
    uint8_t* data_;  ///< Raw image data buffer / 原始图像数据缓冲区
    
    /**
     * @brief Allocate memory for image data / 为图像数据分配内存
     */
    void allocate();
    
    /**
     * @brief Deallocate memory / 释放内存
     */
    void deallocate();
    
    /**
     * @brief Check if coordinates are valid / 检查坐标是否有效
     * @param x X coordinate / X 坐标
     * @param y Y coordinate / Y 坐标
     * @return true if valid, false otherwise / 有效返回 true，否则返回 false
     */
    bool isValidCoordinate(int x, int y) const;
    
    /**
     * @brief Get pixel index in data buffer / 获取数据缓冲区中的像素索引
     * @param x X coordinate / X 坐标
     * @param y Y coordinate / Y 坐标
     * @param c Channel index / 通道索引
     * @return Linear index in data array / 数据数组中的线性索引
     */
    int getIndex(int x, int y, int c = 0) const;
    
    /**
     * @brief Detect image format from file header / 从文件头检测图像格式
     * @param filename Path to image file / 图像文件路径
     * @return Format string ("BMP", "JPEG", "PNG", or "UNKNOWN")
     *         格式字符串（"BMP"、"JPEG"、"PNG" 或 "UNKNOWN"）
     */
    static std::string detectImageFormat(const std::string& filename);
};

} // namespace liteimage

#endif // LITEIMAGE_IMAGE_H
