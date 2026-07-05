# 配置文件说明

本项目的各项参数均通过 `config` 目录下的 YAML 文件进行配置。要使系统适配您的机器人硬件，请仔细阅读并修改以下文件。

## 文件列表

*   `camera.yaml`
*   `algorithm.yaml`
*   `hardware.yaml`

---

## `camera.yaml`

用于配置相机相关的参数。

*   **`device_id`** (int): 相机设备索引。Linux 下通常为 `/dev/videoX` 对应的数字 X
*   **`width`**, **`height`** (int): 相机捕获图像的分辨率。**可根据需要修改**。
*   **`fps`** (double): 相机帧率。**可根据需要修改**。
*   **`calibration_file`** (string): 相机标定文件的路径。该文件应包含相机内参矩阵和畸变系数。**必须修改**为您的相机标定结果文件。

    *   **生成标定文件**:
        *   使用 OpenCV 等工具拍摄棋盘格标定板图像。
        *   运行标定程序（例如 OpenCV 自带的 `calibrateCamera` 函数）。
        *   将结果保存为 YAML 格式文件（例如 `my_camera_calib.yaml`）。
        *   将 `calibration_file` 的值设置为 `"my_camera_calib.yaml"` (如果文件在项目根目录) 或相应路径。

---

## `algorithm.yaml`

用于配置视觉算法相关的参数。

*   **`detector`**:
    *   **`light_min_ratio`**, **`light_max_ratio`** (double): 灯条最小/最大宽高比阈值。
    *   **`light_min_angle`**, **`light_max_angle`** (double): 灯条角度阈值。
    *   **`armor_aspect_ratio_min`**, **`armor_aspect_ratio_max`** (double): 装甲板最小/最大宽高比阈值。
    *   **`armor_std_dev_threshold`** (double): 装甲板内部像素标准差阈值。
    *   *(这些参数影响装甲板检测的灵敏度和鲁棒性，需要根据实际环境和目标特性进行调整)*

*   **`tracker`**:
    *   **`roi_stretch`** (double): ROI 预测时的放大倍数。

*   **`prediction`**:
    *   **`process_noise_std`** (double): 卡尔曼滤波器的过程噪声标准差。
    *   **`measurement_noise_std`** (double): 卡尔曼滤波器的测量噪声标准差。
    *   *(这些参数影响预测的平滑度和响应速度，需要根据目标运动特性和测量精度进行调整)*

---

## `hardware.yaml`

用于配置与机器人硬件相关的参数。

*   **`serial_port`** (string): 串口设备路径。Linux 下通常是 `/dev/ttyUSB0` 或 `/dev/ttyACM0`。Windows 下是 `COMX`。**需要修改**为您的实际串口。
*   **`serial_baudrate`** (int): 串口波特率。**必须修改**为与下位机（如 STM32）固件设置一致的值。
*   **`armor`**:
    *   **`small`**:
        *   **`half_width_mm`**, **`half_height_mm`** (double): 小装甲板的半宽和半高（毫米）。**需要修改**为实际装甲板尺寸。
    *   **`big`**:
        *   **`half_width_mm`**, **`half_height_mm`** (double): 大装甲板的半宽和半高（毫米）。**需要修改**为实际装甲板尺寸。
*   **`offset`**:
    *   **`x_mm`**, **`y_mm`**, **`z_mm`** (double): 相机光心相对于云台中心（或您定义的坐标原点）在 X, Y, Z 方向的偏移（毫米）。**必须修改**，以确保角度解算的准确性。X 通常指向机器人前方，Y 指向左方，Z 指向上方。

---
