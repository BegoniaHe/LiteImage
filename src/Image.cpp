/**
 * @file Image.cpp
 * @brief Implementation of Image class basic operations
 *        Image 类基本操作的实现
 */

#include "liteimage/Image.h"
#include <cstring>
#include <algorithm>
#include <cassert>
#include <cmath>

namespace liteimage {

// ========== Constructors and Destructor / 构造函数与析构函数 ==========

Image::Image()
    : width_(0), height_(0), channels_(0), data_(nullptr) {
}

Image::Image(int width, int height, int channels)
    : width_(width), height_(height), channels_(channels), data_(nullptr) {
    assert(width > 0 && height > 0 && "Image dimensions must be positive / 图像尺寸必须为正数");
    assert((channels == 1 || channels == 3) && "Channels must be 1 or 3 / 通道数必须为 1 或 3");
    allocate();
}

Image::Image(const Image& other)
    : width_(other.width_), height_(other.height_), channels_(other.channels_), data_(nullptr) {
    if (other.data_) {
        allocate();
        std::memcpy(data_, other.data_, width_ * height_ * channels_);
    }
}

Image::Image(Image&& other) noexcept
    : width_(other.width_), height_(other.height_), channels_(other.channels_), data_(other.data_) {
    other.width_ = 0;
    other.height_ = 0;
    other.channels_ = 0;
    other.data_ = nullptr;
}

Image& Image::operator=(const Image& other) {
    if (this != &other) {
        deallocate();
        width_ = other.width_;
        height_ = other.height_;
        channels_ = other.channels_;
        if (other.data_) {
            allocate();
            std::memcpy(data_, other.data_, width_ * height_ * channels_);
        }
    }
    return *this;
}

Image& Image::operator=(Image&& other) noexcept {
    if (this != &other) {
        deallocate();
        width_ = other.width_;
        height_ = other.height_;
        channels_ = other.channels_;
        data_ = other.data_;
        
        other.width_ = 0;
        other.height_ = 0;
        other.channels_ = 0;
        other.data_ = nullptr;
    }
    return *this;
}

Image::~Image() {
    deallocate();
}

// ========== Basic Properties / 基本属性 ==========

int Image::getWidth() const {
    return width_;
}

int Image::getHeight() const {
    return height_;
}

int Image::getChannels() const {
    return channels_;
}

bool Image::isEmpty() const {
    return data_ == nullptr || width_ == 0 || height_ == 0;
}

int Image::getTotalPixels() const {
    return width_ * height_;
}

// ========== Pixel Access / 像素访问 ==========

uint8_t Image::getPixel(int x, int y, int c) const {
    assert(isValidCoordinate(x, y) && "Coordinates out of bounds / 坐标越界");
    assert(c >= 0 && c < channels_ && "Channel index out of bounds / 通道索引越界");
    return data_[getIndex(x, y, c)];
}

void Image::setPixel(int x, int y, uint8_t value, int c) {
    assert(isValidCoordinate(x, y) && "Coordinates out of bounds / 坐标越界");
    assert(c >= 0 && c < channels_ && "Channel index out of bounds / 通道索引越界");
    data_[getIndex(x, y, c)] = value;
}

uint8_t* Image::getData() {
    return data_;
}

const uint8_t* Image::getData() const {
    return data_;
}

// ========== Channel Operations / 通道操作 ==========

void Image::toGray() {
    if (channels_ == 1) {
        return; // Already grayscale / 已经是灰度图
    }
    
    assert(channels_ == 3 && "Can only convert RGB to grayscale / 只能将 RGB 转换为灰度");
    
    // Create new grayscale data / 创建新的灰度数据
    uint8_t* grayData = new uint8_t[width_ * height_];
    
    // Convert using weighted average / 使用加权平均进行转换
    // Gray = 0.299*R + 0.587*G + 0.114*B
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            int idx = (y * width_ + x) * channels_;
            float r = data_[idx];
            float g = data_[idx + 1];
            float b = data_[idx + 2];
            
            uint8_t gray = static_cast<uint8_t>(0.299f * r + 0.587f * g + 0.114f * b + 0.5f);
            grayData[y * width_ + x] = gray;
        }
    }
    
    // Replace current data / 替换当前数据
    delete[] data_;
    data_ = grayData;
    channels_ = 1;
}

void Image::split(std::vector<Image>& channels) const {
    channels.clear();
    channels.reserve(channels_);
    
    for (int c = 0; c < channels_; ++c) {
        Image channel(width_, height_, 1);
        for (int y = 0; y < height_; ++y) {
            for (int x = 0; x < width_; ++x) {
                channel.setPixel(x, y, getPixel(x, y, c));
            }
        }
        channels.push_back(std::move(channel));
    }
}

Image Image::merge(const std::vector<Image>& channels) {
    assert(!channels.empty() && "Cannot merge empty channel list / 无法合并空通道列表");
    
    int width = channels[0].getWidth();
    int height = channels[0].getHeight();
    int numChannels = static_cast<int>(channels.size());
    
    // Verify all channels have same dimensions / 验证所有通道具有相同尺寸
    for (const auto& ch : channels) {
        assert(ch.getWidth() == width && ch.getHeight() == height &&
               "All channels must have same dimensions / 所有通道必须具有相同尺寸");
        assert(ch.getChannels() == 1 && "Input images must be single-channel / 输入图像必须为单通道");
    }
    
    Image result(width, height, numChannels);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            for (int c = 0; c < numChannels; ++c) {
                result.setPixel(x, y, channels[c].getPixel(x, y), c);
            }
        }
    }
    
    return result;
}

// ========== Point Operations / 点操作 ==========

void Image::invert() {
    int totalElements = width_ * height_ * channels_;
    for (int i = 0; i < totalElements; ++i) {
        data_[i] = 255 - data_[i];
    }
}

void Image::normalize() {
    int totalElements = width_ * height_ * channels_;
    
    // Find min and max / 查找最小值和最大值
    uint8_t minVal = 255, maxVal = 0;
    for (int i = 0; i < totalElements; ++i) {
        if (data_[i] < minVal) minVal = data_[i];
        if (data_[i] > maxVal) maxVal = data_[i];
    }
    
    // Avoid division by zero / 避免除零
    if (maxVal == minVal) {
        return;
    }
    
    // Stretch to full range [0, 255] / 拉伸到全范围 [0, 255]
    float scale = 255.0f / (maxVal - minVal);
    for (int i = 0; i < totalElements; ++i) {
        data_[i] = static_cast<uint8_t>((data_[i] - minVal) * scale + 0.5f);
    }
}

void Image::threshold(uint8_t threshold) {
    int totalElements = width_ * height_ * channels_;
    for (int i = 0; i < totalElements; ++i) {
        data_[i] = (data_[i] >= threshold) ? 255 : 0;
    }
}

void Image::adjustBrightness(int delta) {
    int totalElements = width_ * height_ * channels_;
    for (int i = 0; i < totalElements; ++i) {
        int newValue = static_cast<int>(data_[i]) + delta;
        data_[i] = static_cast<uint8_t>(std::max(0, std::min(255, newValue)));
    }
}

void Image::adjustContrast(float factor) {
    int totalElements = width_ * height_ * channels_;
    for (int i = 0; i < totalElements; ++i) {
        float newValue = (data_[i] - 128.0f) * factor + 128.0f;
        data_[i] = static_cast<uint8_t>(std::max(0.0f, std::min(255.0f, newValue + 0.5f)));
    }
}

// ========== Histogram / 直方图 ==========

void Image::getHistogram(std::vector<int>& hist) const {
    hist.assign(256 * channels_, 0);
    
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            for (int c = 0; c < channels_; ++c) {
                uint8_t value = getPixel(x, y, c);
                hist[c * 256 + value]++;
            }
        }
    }
}

void Image::equalizeHistogram() {
    // Currently only supports grayscale images / 当前仅支持灰度图像
    assert(channels_ == 1 && "Histogram equalization only supports grayscale images / 直方图均衡化仅支持灰度图像");
    
    // Calculate histogram / 计算直方图
    std::vector<int> hist(256, 0);
    for (int i = 0; i < width_ * height_; ++i) {
        hist[data_[i]]++;
    }
    
    // Calculate cumulative distribution function (CDF) / 计算累积分布函数 (CDF)
    std::vector<int> cdf(256, 0);
    cdf[0] = hist[0];
    for (int i = 1; i < 256; ++i) {
        cdf[i] = cdf[i - 1] + hist[i];
    }
    
    // Find minimum non-zero CDF value / 查找最小非零 CDF 值
    int cdfMin = cdf[0];
    for (int i = 0; i < 256; ++i) {
        if (cdf[i] > 0) {
            cdfMin = cdf[i];
            break;
        }
    }
    
    // Create lookup table / 创建查找表
    std::vector<uint8_t> lut(256);
    int totalPixels = width_ * height_;
    for (int i = 0; i < 256; ++i) {
        lut[i] = static_cast<uint8_t>(
            ((cdf[i] - cdfMin) * 255.0f / (totalPixels - cdfMin)) + 0.5f
        );
    }
    
    // Apply lookup table / 应用查找表
    for (int i = 0; i < totalPixels; ++i) {
        data_[i] = lut[data_[i]];
    }
}

// ========== Geometric Transformations / 几何变换 ==========

void Image::flip(bool horizontal, bool vertical) {
    if (!horizontal && !vertical) {
        return;
    }
    
    Image temp(*this);
    
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            int srcX = horizontal ? (width_ - 1 - x) : x;
            int srcY = vertical ? (height_ - 1 - y) : y;
            
            for (int c = 0; c < channels_; ++c) {
                setPixel(x, y, temp.getPixel(srcX, srcY, c), c);
            }
        }
    }
}

Image Image::crop(int x, int y, int width, int height) const {
    assert(x >= 0 && y >= 0 && "Crop coordinates must be non-negative / 裁剪坐标必须为非负数");
    assert(x + width <= width_ && y + height <= height_ &&
           "Crop region exceeds image bounds / 裁剪区域超出图像边界");
    
    Image result(width, height, channels_);
    
    for (int dy = 0; dy < height; ++dy) {
        for (int dx = 0; dx < width; ++dx) {
            for (int c = 0; c < channels_; ++c) {
                result.setPixel(dx, dy, getPixel(x + dx, y + dy, c), c);
            }
        }
    }
    
    return result;
}

// ========== Private Helper Functions / 私有辅助函数 ==========

void Image::allocate() {
    int totalSize = width_ * height_ * channels_;
    if (totalSize > 0) {
        data_ = new uint8_t[totalSize];
        std::memset(data_, 0, totalSize); // Initialize to zero / 初始化为零
    }
}

void Image::deallocate() {
    if (data_) {
        delete[] data_;
        data_ = nullptr;
    }
}

bool Image::isValidCoordinate(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

int Image::getIndex(int x, int y, int c) const {
    return (y * width_ + x) * channels_ + c;
}

} // namespace liteimage
