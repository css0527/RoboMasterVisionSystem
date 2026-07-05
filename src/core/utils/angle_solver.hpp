#ifndef ANGLE_SOLVER_HPP
#define ANGLE_SOLVER_HPP

#include <opencv2/opencv.hpp>
#include <yaml-cpp/yaml.h>
#include <vector>


struct TargetInfo {
    std::vector<cv::Point2f> vertices; // 4 corners
    std::string type; // "small" or "big"
    cv::Point2f center;
    double distance; // Estimated distance (mm)
    double yaw;      // Estimated yaw angle (degrees)
    double pitch;    // Estimated pitch angle (degrees)
};

/**
 * @brief Solves for the 3D pose of an object using PnP or single-point method.
 */
class AngleSolver {
public:
    AngleSolver(const YAML::Node& config);

    bool solveArmorPose(const std::vector<cv::Point2f>& imagePoints, const std::string& armorType, TargetInfo& targetInfo);
    bool solveSinglePointAngle(const cv::Point2f& pixelCoord, double& yaw, double& pitch);

private:
    // cv::Mat cameraMatrix_;
    // cv::Mat distCoeffs_;
    std::vector<cv::Point3f> smallArmorObjPoints_;
    std::vector<cv::Point3f> bigArmorObjPoints_;
    double offsetX_, offsetY_, offsetZ_; // Camera offset from gimbal center (mm)

    bool loadCameraParameters(const YAML::Node& config);
    bool loadArmorParameters(const YAML::Node& config);
    std::vector<cv::Point3f> createArmorObjectPoints(double halfWidth, double halfHeight);
};

#endif // ANGLE_SOLVER_HPP
