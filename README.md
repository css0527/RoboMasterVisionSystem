# RoboMaster Vision System C++

这是一个基于 C++ 的 RoboMaster 自动瞄准视觉系统框架。该项目旨在提供一个模块化、可配置的视觉解决方案，支持装甲板识别、位姿解算、目标预测和串口通信等功能。

## 特性

*   **模块化设计**：代码结构清晰，各功能模块（检测、追踪、角度解算、通信）独立。
*   **高度可配置**：通过 YAML 配置文件轻松适配不同的硬件（相机、云台、串口）和算法参数。
*   **集成卡尔曼滤波**：包含用于目标预测的卡尔曼滤波器。
*   **标准化接口**：提供可扩展的串口通信协议接口。

## 快速开始

1.  **克隆仓库**:
    ```bash
    git clone https://github.com/css0527/RoboMasterVisionSystem
    cd RoboMasterVisionCpp

    ```

2.  **安装依赖**:
    *   [OpenCV](https://opencv.org/)
    *   [yaml-cpp](https://github.com/jbeder/yaml-cpp)
    *   [CMake](https://cmake.org/)
    *   (可选) Boost.Asio 或 libserial 用于串口通信

3.  **配置项目**:
    *   修改 `config/` 目录下的 YAML 文件以适配您的硬件和需求。
    *   详见 `config/README.md`。

4.  **编译**:
    ```bash
    mkdir build
    cd build
    cmake ..
    make -j $ (nproc)

    ```

5.  **运行**:
    ```bash
    ./RoboMasterVisionCpp

    ```

## 目录结构

*   `src/`: 源代码目录。
    *   `core/`: 核心功能模块。
    *   `hardware/`: 硬件交互模块（如串口）。
    *   `pipeline/`: 主处理管道。
    *   `third_party/`: 第三方库（如果有的话）。
*   `config/`: 配置文件目录。**此目录下的 `README.md` 详细说明了如何进行配置**。
*   `build/`: (编译时生成) 编译产物存放目录。

## 许可证

[MIT License](LICENSE)
