# 源代码说明

本目录包含项目的 C++ 源代码。

## 目录结构

*   `main.cpp`: 程序入口点，初始化配置并启动主处理管道。
*   `core/`: 核心算法与功能模块。
    *   `detector/`: 装甲板检测相关代码 (`armor_detector.*`)。
    *   `tracker/`: 目标追踪与预测相关代码 (`roi_predictor.*`, `kalman_tracker.*`)。
    *   `utils/`: 通用工具类 (`angle_solver.*`, `coordinate_transform.*`, `config_loader.*`, `logger.*`)。
    *   `camera/`: 相机管理 (`camera_manager.*`)。
*   `hardware/`: 硬件接口层，主要负责串口通信 (`serial_protocol.*`)。
*   `pipeline/`: 定义了整个视觉系统的主处理流程 (`main_pipeline.*`)。
*   `third_party/`: (如果使用) 存放第三方库的头文件或源码。

## 设计理念

*   **模块化**: 各个功能模块相对独立，便于维护和替换。
*   **配置驱动**: 通过 `config_loader` 读取 `config/` 目录下的 YAML 文件，实现参数的外部配置。
*   **面向接口**: `serial_protocol` 模块可设计为接口形式，方便用户适配不同的通信协议。
