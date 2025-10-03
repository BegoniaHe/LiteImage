/**
 * @file ImageIO.cpp
 * @brief Implementation of image file I/O operations
 *        图像文件输入输出操作的实现
 */

#include "liteimage/Image.h"
#include "liteimage/Util.h"
#include <fstream>
#include <cstring>
#include <algorithm>
#include <iostream>

namespace liteimage
{

    // ========== BMP File Format Structures / BMP 文件格式结构 ==========

#pragma pack(push, 1)
    struct BMPFileHeader
    {
        uint16_t fileType{0x4D42}; // "BM" in little-endian / 小端序的 "BM"
        uint32_t fileSize{0};      // File size in bytes / 文件大小（字节）
        uint16_t reserved1{0};     // Reserved / 保留
        uint16_t reserved2{0};     // Reserved / 保留
        uint32_t offsetData{0};    // Start position of pixel data / 像素数据起始位置
    };

    struct BMPInfoHeader
    {
        uint32_t size{0};            // Header size (40 bytes) / 头部大小（40字节）
        int32_t width{0};            // Image width / 图像宽度
        int32_t height{0};           // Image height / 图像高度
        uint16_t planes{1};          // Number of color planes / 颜色平面数
        uint16_t bitCount{0};        // Bits per pixel / 每像素位数
        uint32_t compression{0};     // Compression type / 压缩类型
        uint32_t sizeImage{0};       // Image size (can be 0 for uncompressed) / 图像大小（未压缩时可为0）
        int32_t xPixelsPerMeter{0};  // Horizontal resolution / 水平分辨率
        int32_t yPixelsPerMeter{0};  // Vertical resolution / 垂直分辨率
        uint32_t colorsUsed{0};      // Number of colors in palette / 调色板颜色数
        uint32_t colorsImportant{0}; // Important colors / 重要颜色数
    };
#pragma pack(pop)

    // ========== Format Detection / 格式检测 ==========

    std::string Image::detectImageFormat(const std::string &filename)
    {
        std::ifstream file(filename, std::ios::binary);
        if (!file.is_open())
        {
            return "UNKNOWN";
        }

        // Read first 8 bytes to detect format / 读取前8字节以检测格式
        uint8_t header[8] = {0};
        file.read(reinterpret_cast<char *>(header), 8);
        file.close();

        // BMP: starts with "BM" / BMP：以 "BM" 开头
        if (header[0] == 0x42 && header[1] == 0x4D)
        {
            return "BMP";
        }

        // PNG: starts with PNG signature / PNG：以 PNG 签名开头
        // 89 50 4E 47 0D 0A 1A 0A
        if (header[0] == 0x89 && header[1] == 0x50 && header[2] == 0x4E && header[3] == 0x47)
        {
            return "PNG";
        }

        // JPEG: starts with FFD8 / JPEG：以 FFD8 开头
        if (header[0] == 0xFF && header[1] == 0xD8)
        {
            return "JPEG";
        }

        return "UNKNOWN";
    }

    // ========== Generic Load Function / 通用加载函数 ==========

    bool Image::load(const std::string &filename)
    {
        // Detect format / 检测格式
        std::string format = detectImageFormat(filename);

        if (format == "BMP")
        {
            return loadBMP(filename);
        }
        else if (format == "JPEG")
        {
            return loadJPEG(filename);
        }
        else if (format == "PNG")
        {
            return loadPNG(filename);
        }
        else
        {
            std::cerr << "Unknown or unsupported image format: " << filename << std::endl;
            std::cerr << "未知或不支持的图像格式: " << filename << std::endl;
            return false;
        }
    }

    // ========== Generic Save Function / 通用保存函数 ==========

    bool Image::save(const std::string &filename) const
    {
        std::string ext = util::getFileExtension(filename);

        if (ext == "bmp")
        {
            return saveBMP(filename);
        }
        else if (ext == "jpg" || ext == "jpeg")
        {
            return saveJPEG(filename);
        }
        else if (ext == "png")
        {
            return savePNG(filename);
        }
        else
        {
            std::cerr << "Unsupported file extension: " << ext << std::endl;
            std::cerr << "不支持的文件扩展名: " << ext << std::endl;
            return false;
        }
    }

    // ========== BMP Format I/O / BMP 格式输入输出 ==========

    bool Image::loadBMP(const std::string &filename)
    {
        std::ifstream file(filename, std::ios::binary);
        if (!file.is_open())
        {
            std::cerr << "Failed to open file: " << filename << std::endl;
            std::cerr << "无法打开文件: " << filename << std::endl;
            return false;
        }

        // Read file header / 读取文件头
        BMPFileHeader fileHeader;
        file.read(reinterpret_cast<char *>(&fileHeader), sizeof(fileHeader));

        if (fileHeader.fileType != 0x4D42)
        {
            std::cerr << "Not a valid BMP file / 不是有效的 BMP 文件" << std::endl;
            return false;
        }

        // Read info header / 读取信息头
        BMPInfoHeader infoHeader;
        file.read(reinterpret_cast<char *>(&infoHeader), sizeof(infoHeader));

        // Only support uncompressed BMP / 仅支持未压缩的 BMP
        if (infoHeader.compression != 0)
        {
            std::cerr << "Compressed BMP not supported / 不支持压缩的 BMP" << std::endl;
            return false;
        }

        // Only support 8-bit (grayscale) and 24-bit (RGB) / 仅支持 8 位（灰度）和 24 位（RGB）
        if (infoHeader.bitCount != 8 && infoHeader.bitCount != 24)
        {
            std::cerr << "Only 8-bit and 24-bit BMP supported / 仅支持 8 位和 24 位 BMP" << std::endl;
            return false;
        }

        // Setup image dimensions / 设置图像尺寸
        width_ = infoHeader.width;
        height_ = std::abs(infoHeader.height);
        channels_ = (infoHeader.bitCount == 24) ? 3 : 1;

        deallocate();
        allocate();

        // Seek to pixel data / 定位到像素数据
        file.seekg(fileHeader.offsetData, std::ios::beg);

        // BMP rows are padded to multiples of 4 bytes / BMP 行填充到 4 字节的倍数
        int rowPadding = (4 - (width_ * channels_) % 4) % 4;
        bool topDown = (infoHeader.height < 0); // Negative height means top-down / 负高度表示自上而下

        // Read palette for 8-bit images / 为 8 位图像读取调色板
        std::vector<uint8_t> palette;
        if (channels_ == 1)
        {
            file.seekg(sizeof(BMPFileHeader) + sizeof(BMPInfoHeader), std::ios::beg);
            palette.resize(256 * 4); // BGRA format / BGRA 格式
            file.read(reinterpret_cast<char *>(palette.data()), 256 * 4);
            file.seekg(fileHeader.offsetData, std::ios::beg);
        }

        // Read pixel data / 读取像素数据
        std::vector<uint8_t> rowData(width_ * channels_ + rowPadding);
        for (int y = 0; y < height_; ++y)
        {
            int rowIndex = topDown ? y : (height_ - 1 - y);
            file.read(reinterpret_cast<char *>(rowData.data()), rowData.size());

            for (int x = 0; x < width_; ++x)
            {
                if (channels_ == 3)
                {
                    // BMP stores pixels in BGR order / BMP 以 BGR 顺序存储像素
                    uint8_t b = rowData[x * 3 + 0];
                    uint8_t g = rowData[x * 3 + 1];
                    uint8_t r = rowData[x * 3 + 2];
                    setPixel(x, rowIndex, r, 0);
                    setPixel(x, rowIndex, g, 1);
                    setPixel(x, rowIndex, b, 2);
                }
                else
                {
                    // Grayscale / 灰度
                    setPixel(x, rowIndex, rowData[x]);
                }
            }
        }

        file.close();
        return true;
    }

    bool Image::saveBMP(const std::string &filename) const
    {
        if (isEmpty())
        {
            std::cerr << "Cannot save empty image / 无法保存空图像" << std::endl;
            return false;
        }

        std::ofstream file(filename, std::ios::binary);
        if (!file.is_open())
        {
            std::cerr << "Failed to create file: " << filename << std::endl;
            std::cerr << "无法创建文件: " << filename << std::endl;
            return false;
        }

        // Calculate row padding / 计算行填充
        int rowPadding = (4 - (width_ * channels_) % 4) % 4;
        int rowSize = width_ * channels_ + rowPadding;

        // Setup headers / 设置头部
        BMPFileHeader fileHeader;
        BMPInfoHeader infoHeader;

        int paletteSize = (channels_ == 1) ? 256 * 4 : 0;
        fileHeader.offsetData = sizeof(BMPFileHeader) + sizeof(BMPInfoHeader) + paletteSize;
        fileHeader.fileSize = fileHeader.offsetData + rowSize * height_;

        infoHeader.size = sizeof(BMPInfoHeader);
        infoHeader.width = width_;
        infoHeader.height = height_; // Positive = bottom-up / 正数 = 自下而上
        infoHeader.planes = 1;
        infoHeader.bitCount = (channels_ == 1) ? 8 : 24;
        infoHeader.compression = 0;
        infoHeader.sizeImage = rowSize * height_;

        // Write headers / 写入头部
        file.write(reinterpret_cast<const char *>(&fileHeader), sizeof(fileHeader));
        file.write(reinterpret_cast<const char *>(&infoHeader), sizeof(infoHeader));

        // Write palette for grayscale / 为灰度图写入调色板
        if (channels_ == 1)
        {
            for (int i = 0; i < 256; ++i)
            {
                uint8_t color[4] = {static_cast<uint8_t>(i), static_cast<uint8_t>(i),
                                    static_cast<uint8_t>(i), 0};
                file.write(reinterpret_cast<const char *>(color), 4);
            }
        }

        // Write pixel data (bottom-up) / 写入像素数据（自下而上）
        std::vector<uint8_t> padding(rowPadding, 0);
        for (int y = height_ - 1; y >= 0; --y)
        {
            for (int x = 0; x < width_; ++x)
            {
                if (channels_ == 3)
                {
                    // Write in BGR order / 以 BGR 顺序写入
                    uint8_t r = getPixel(x, y, 0);
                    uint8_t g = getPixel(x, y, 1);
                    uint8_t b = getPixel(x, y, 2);
                    file.put(b);
                    file.put(g);
                    file.put(r);
                }
                else
                {
                    file.put(getPixel(x, y));
                }
            }
            // Write padding / 写入填充
            if (rowPadding > 0)
            {
                file.write(reinterpret_cast<const char *>(padding.data()), rowPadding);
            }
        }

        file.close();
        return true;
    }

    // ========== JPEG Format I/O / JPEG 格式输入输出 ==========

    bool Image::loadJPEG(const std::string &filename)
    {
        // Note: This is a placeholder implementation
        // 注意：这是一个占位符实现
        // Full JPEG decoding requires external library or complex implementation
        // 完整的 JPEG 解码需要外部库或复杂实现
        (void)filename; // Suppress unused parameter warning / 抑制未使用参数警告
        std::cerr << "JPEG loading not yet implemented / JPEG 加载尚未实现" << std::endl;
        std::cerr << "Consider using a library like stb_image for JPEG support" << std::endl;
        std::cerr << "考虑使用 stb_image 等库来支持 JPEG" << std::endl;
        return false;
    }

    bool Image::saveJPEG(const std::string &filename, int quality) const
    {
        // Note: This is a placeholder implementation
        // 注意：这是一个占位符实现
        (void)filename; // Suppress unused parameter warning / 抑制未使用参数警告
        (void)quality;  // Suppress unused parameter warning / 抑制未使用参数警告
        std::cerr << "JPEG saving not yet implemented / JPEG 保存尚未实现" << std::endl;
        std::cerr << "Consider using a library like stb_image_write for JPEG support" << std::endl;
        std::cerr << "考虑使用 stb_image_write 等库来支持 JPEG" << std::endl;
        return false;
    }

    // ========== PNG Format I/O / PNG 格式输入输出 ==========

    bool Image::loadPNG(const std::string &filename)
    {
        // Note: This is a placeholder implementation
        // 注意：这是一个占位符实现
        // Full PNG decoding requires external library or complex implementation
        // 完整的 PNG 解码需要外部库或复杂实现
        (void)filename; // Suppress unused parameter warning / 抑制未使用参数警告
        std::cerr << "PNG loading not yet implemented / PNG 加载尚未实现" << std::endl;
        std::cerr << "Consider using a library like stb_image for PNG support" << std::endl;
        std::cerr << "考虑使用 stb_image 等库来支持 PNG" << std::endl;
        return false;
    }

    bool Image::savePNG(const std::string &filename) const
    {
        // Note: This is a placeholder implementation
        // 注意：这是一个占位符实现
        (void)filename; // Suppress unused parameter warning / 抑制未使用参数警告
        std::cerr << "PNG saving not yet implemented / PNG 保存尚未实现" << std::endl;
        std::cerr << "Consider using a library like stb_image_write for PNG support" << std::endl;
        std::cerr << "考虑使用 stb_image_write 等库来支持 PNG" << std::endl;
        return false;
    }

} // namespace liteimage
