#ifndef CAMERA_MANAGER_HPP
#define CAMERA_MANAGER_HPP

#include <opencv2/opencv.hpp>
#include <yaml-cpp/yaml.h>
#include <memory>

/**
 * @brief Manages camera capture and basic properties.
 */
class CameraManager {
public:
    CameraManager(const YAML::Node& config);
    ~CameraManager();

    bool initialize();
    cv::Mat readFrame();
    bool isOpened() const;

private:
    std::unique_ptr<cv::VideoCapture> cap_;
    int deviceId_;
    double fps_;
    cv::Size resolution_;
    std::string calibrationFile_;

    bool loadCalibration();
    // Calibration matrices would be stored here
    cv::Mat cameraMatrix_, distCoeffs_;
};

#endif // CAMERA_MANAGER_HPP
