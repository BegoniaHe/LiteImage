# LiteImage - 数字图像处理教学库

一个零依赖、纯C++实现的图像处理教学库，专为本科生数字图像处理课程设计。

## 项目概况

- **开发语言**: C++17
- **代码行数**: 3237 行（含注释和文档）
- **核心库**: 1436 行
- **示例代码**: 439 行  
- **测试代码**: 731 行
- **头文件**: 631 行
- **依赖**: 零依赖，仅使用C++标准库

## 目录

## 简介

LiteImage 是一个面向本科生数字图像处理入门教学的 C++ 库，专为深度理解图像底层原理和编程实践而设计。

核心特点：

- 零依赖：完全采用 C++ 标准库实现，无需任何第三方库
- 教学友好：详细的中英文对照注释，适合教学和学习
- 接口直观：API 风格贴近 OpenCV/CImg，便于后续工程迁移
- 功能完整：支持图像读写、滤波、变换、边缘检测等常用算法
- 开源免费：Unlicense 许可证，可自由用于教学和研究
- 智能读取：load() 函数自动检测并支持 BMP、JPEG、PNG 等格式

## 功能特性

#### 1. 图像数据管理

- 灰度图（1通道）和 RGB 彩色图（3通道）支持
- 连续内存布局，类似 OpenCV Mat
- 完整的构造、拷贝、移动语义支持

#### 2. 文件输入输出

- **BMP 格式**：完整支持 8 位和 24 位 BMP 读写
- **自动格式检测**：`load()` 函数自动识别 BMP/JPEG/PNG 格式
- **通用保存接口**：`save()` 根据文件扩展名自动选择格式
- JPEG 和 PNG 支持（占位符实现，可扩展）

#### 3. 基础图像操作

- 像素访问：`getPixel()`, `setPixel()`
- 通道操作：`split()`, `merge()`, `toGray()`
- 点操作：`invert()`, `normalize()`, `threshold()`, `adjustBrightness()`, `adjustContrast()`
- 直方图：`getHistogram()`, `equalizeHistogram()`

#### 4. 滤波与卷积

- 通用卷积：`convolve()` 支持自定义卷积核
- 常用滤波器：高斯模糊、盒式模糊、中值滤波、锐化
- 边界处理：零填充、复制填充、反射填充、环绕填充

#### 5. 边缘检测

- Sobel 算子
- Prewitt 算子
- Laplacian 算子
- Canny 边缘检测（含非极大值抑制和双阈值）

#### 6. 几何变换

- 仿射变换：`affineTransform()` 支持 2x3 或 3x3 矩阵
- 旋转、缩放、平移、剪切
- 翻转：`flip()` 水平/垂直翻转
- 调整大小：`resize()` 支持最近邻和双线性插值
- 裁剪：`crop()`

#### 7. 形态学操作

- 腐蚀：`erode()`
- 膨胀：`dilate()`
- 开运算：`morphOpen()`
- 闭运算：`morphClose()`

### 快速开始

#### 环境要求

- C++17 或更高版本
- CMake 3.10 或更高版本
- 支持的编译器：GCC, Clang, MSVC

#### 构建步骤

```bash
# 克隆仓库
git clone https://github.com/BegoniaHe/LiteImage.git
cd LiteImage

# 创建构建目录
mkdir build && cd build

# 配置和构建
cmake ..
cmake --build .

# 运行示例
./basic_usage
./convolution_demo
./edge_detection_demo
./affine_transform_demo

# 运行测试
./test_image
./test_io
./test_transforms
./test_filters
```

### 使用示例

#### 基础示例

```cpp
#include "liteimage/Image.h"
#include "liteimage/Util.h"

int main() {
    // 创建图像
    liteimage::Image img(256, 256, 1);
    
    // 填充渐变
    for (int y = 0; y < img.getHeight(); ++y) {
        for (int x = 0; x < img.getWidth(); ++x) {
            img.setPixel(x, y, (x + y) / 2);
        }
    }
    
    // 保存图像
    img.saveBMP("gradient.bmp");
    
    // 自动加载图像（自动检测格式）
    liteimage::Image loaded;
    loaded.load("gradient.bmp");  // 自动检测 BMP 格式
    
    // 应用滤波
    loaded.gaussianBlur(5, 1.5f);
    loaded.save("blurred.bmp");  // 根据扩展名自动保存
    
    return 0;
}
```

#### 边缘检测示例

```cpp
#include "liteimage/Image.h"

int main() {
    liteimage::Image img;
    img.load("input.bmp");  // 自动检测格式
    
    // Sobel 边缘检测
    liteimage::Image sobel(img);
    sobel.sobelEdge();
    sobel.saveBMP("sobel_edges.bmp");
    
    // Canny 边缘检测
    liteimage::Image canny(img);
    canny.cannyEdge(50, 150);
    canny.saveBMP("canny_edges.bmp");
    
    return 0;
}
```

#### 几何变换示例

```cpp
#include "liteimage/Image.h"
#include "liteimage/Util.h"

int main() {
    liteimage::Image img;
    img.load("input.bmp");
    
    // 旋转 45 度
    img.rotate(45.0f);
    img.save("rotated.bmp");
    
    // 调整大小
    img.resize(512, 512, true); // 使用双线性插值
    
    // 使用仿射变换矩阵
    auto matrix = liteimage::util::makeRotationMatrix(30.0f, 256, 256);
    img.affineTransform(matrix);
    
    return 0;
}
```

### 项目结构

```
LiteImage/
├── include/
│   └── liteimage/
│       ├── Image.h          # 核心 Image 类
│       └── Util.h           # 工具函数
├── src/
│   ├── Image.cpp            # Image 类基本实现
│   ├── ImageIO.cpp          # 文件输入输出
│   ├── ImageFilter.cpp      # 滤波和边缘检测
│   ├── ImageTransform.cpp   # 几何变换
│   └── Util.cpp             # 工具函数实现
├── examples/
│   ├── basic_usage.cpp      # 基础使用示例
│   ├── convolution_demo.cpp # 卷积演示
│   ├── edge_detection_demo.cpp # 边缘检测演示
│   └── affine_transform_demo.cpp # 几何变换演示
├── tests/
│   ├── test_image.cpp       # Image 类测试
│   ├── test_io.cpp          # 输入输出测试
│   ├── test_transforms.cpp  # 变换测试
│   └── test_filters.cpp     # 滤波器测试
├── docs/
│   ├── API.md               # API 文档
│   └── tutorial.md          # 教程
├── CMakeLists.txt           # CMake 构建配置
├── README.md                # 本文件
└── LICENSE                  # 许可证
```

### API 设计理念

- **类 OpenCV 风格**：便于学生后续迁移到 OpenCV
- **英文命名**：与国际标准和工程实践接轨
- **详细注释**：中英文对照，便于理解
- **断言保护**：帮助学生发现和调试错误

### 扩展建议

学生可以通过以下方式扩展本库：

1. **添加新的图像格式支持**：如 JPEG、PNG 的完整实现（建议使用 stb_image）
2. **实现更多滤波器**：双边滤波、导向滤波等
3. **添加色彩空间转换**：RGB ↔ HSV, YCbCr 等
4. **实现图像分割算法**：阈值分割、区域生长等
5. **优化性能**：使用并行计算、SIMD 指令等

### 迁移到 OpenCV

从 LiteImage 迁移到 OpenCV 非常简单：

```cpp
// LiteImage
liteimage::Image img(width, height, channels);
img.setPixel(x, y, value);
img.gaussianBlur(5, 1.5f);

// OpenCV
cv::Mat img(height, width, CV_8UC1);
img.at<uint8_t>(y, x) = value;
cv::GaussianBlur(img, img, cv::Size(5, 5), 1.5);
```

### 常见问题

**Q: 为什么只完整支持 BMP 格式？**  
A: BMP 格式简单，无需额外库即可实现。JPEG/PNG 的完整实现较复杂，建议使用 stb_image 库或作为扩展练习。

**Q: 如何添加对 JPEG/PNG 的完整支持？**  
A: 可以集成 stb_image 单头文件库，或者作为高级练习手动实现解码器。本库已预留接口。

**Q: 性能如何？**  
A: 本库优先考虑可读性和教学性，性能适合教学和小规模实验，不适合生产环境。

**Q: load() 函数如何自动检测格式？**  
A: 通过读取文件头部的魔数（magic number）来识别格式：BMP (0x42 0x4D), PNG (0x89 0x50 0x4E 0x47), JPEG (0xFF 0xD8)。

### 贡献指南

欢迎贡献！请遵循以下步骤：

1. Fork 本仓库
2. 创建功能分支 (`git checkout -b feature/AmazingFeature`)
3. 提交更改 (`git commit -m 'Add some AmazingFeature'`)
4. 推送到分支 (`git push origin feature/AmazingFeature`)
5. 开启 Pull Request
