#include "core/utils/angle_solver.hpp"
#include "core/utils/config_loader.hpp"
#include "core/utils/logger.hpp"
#include <cmath>

AngleSolver::AngleSolver(const YAML::Node& config) {
    loadCameraParameters(config);
    loadArmorParameters(config);
    offsetX_ = ConfigLoader::getValue<double>(config["hardware"]["offset"], "x_mm", 0.0);
    offsetY_ = ConfigLoader::getValue<double>(config["hardware"]["offset"], "y_mm", 0.0);
    offsetZ_ = ConfigLoader::getValue<double>(config["hardware"]["offset"], "z_mm", 0.0);

}

bool AngleSolver::loadCameraParameters(const YAML::Node& config) {
    // Example: Loading from config file or pre-saved file
    // In practice, you'd load from the calibration file saved earlier.
    // This is a placeholder for demonstration.
    cameraMatrix_ = cv::Mat::eye(3, 3, CV_64F);
    distCoeffs_ = cv::Mat::zeros(5, 1, CV_64F);
    return true;
}

bool AngleSolver::loadArmorParameters(const YAML::Node& config) {
    double sw = ConfigLoader::getValue<double>(config["hardware"]["armor"], "small_armor_half_width_mm", 65.0); // Moved to hardware
    double sh = ConfigLoader::getValue<double>(config["hardware"]["armor"], "small_armor_half_height_mm", 27.5);
    double bw = ConfigLoader::getValue<double>(config["hardware"]["armor"], "big_armor_half_width_mm", 110.0);
    double bh = ConfigLoader::getValue<double>(config["hardware"]["armor"], "big_armor_half_height_mm", 27.5);

    smallArmorObjPoints_ = createArmorObjectPoints(sw, sh);
    bigArmorObjPoints_ = createArmorObjectPoints(bw, bh);
    return true;
}

std::vector<cv::Point3f> AngleSolver::createArmorObjectPoints(double halfWidth, double halfHeight) {
    std::vector<cv::Point3f> pts;
    pts.emplace_back(-halfWidth, -halfHeight, 0.0);
    pts.emplace_back(halfWidth, -halfHeight, 0.0);
    pts.emplace_back(halfWidth, halfHeight, 0.0);
    pts.emplace_back(-halfWidth, halfHeight, 0.0);
    return pts;
}

bool AngleSolver::solveArmorPose(const std::vector<cv::Point2f>& imagePoints, const std::string& armorType, TargetInfo& targetInfo, const cv::Mat& cameraMatrix, // Passed from outside
                                 const cv::Mat& distCoeffs) {
    if (imagePoints.size() != 4) {
        Logger::error("PnP requires exactly 4 points.");
        return false;
    }

    const auto& objPoints = (armorType == "big") ? bigArmorObjPoints_ : smallArmorObjPoints_;

    cv::Mat rvec, tvec;
    bool success = cv::solvePnP(objPoints, imagePoints, cameraMatrix_, distCoeffs_, rvec, tvec, false, cv::SOLVEPNP_ITERATIVE);

    if (success) {
        // Correct tvec for camera offset relative to gimbal center
        cv::Vec3d correctedTvec = tvec - cv::Vec3d(offsetX_, offsetY_, offsetZ_);

        targetInfo.distance = cv::norm(correctedTvec);
        targetInfo.yaw = std::atan2(correctedTvec[0], correctedTvec[2]) * 180.0 / CV_PI;
        targetInfo.pitch = std::atan2(correctedTvec[1], correctedTvec[2]) * 180.0 / CV_PI;
        targetInfo.vertices = imagePoints;
        targetInfo.type = armorType;
        targetInfo.center = cv::Point2f(
            (imagePoints[0].x + imagePoints[1].x + imagePoints[2].x + imagePoints[3].x) / 4.0f,
            (imagePoints[0].y + imagePoints[1].y + imagePoints[2].y + imagePoints[3].y) / 4.0f
        );
        return true;
    }
    return false;
}

bool AngleSolver::solveSinglePointAngle(const cv::Point2f& pixelCoord, double& yaw, double& pitch) {
    // Using the pinhole model with distortion correction
    std::vector<cv::Point2f> inPts = {pixelCoord};
    std::vector<cv::Point2f> outPts;

    // Undistort the point
    cv::undistortPoints(inPts, outPts, cameraMatrix_, distCoeffs_, cv::noArray(), cameraMatrix_);

    if (outPts.empty()) return false;

    cv::Point2f undistortedPt = outPts[0];

    double fx = cameraMatrix_.at<double>(0, 0);
    double fy = cameraMatrix_.at<double>(1, 1);
    double cx = cameraMatrix_.at<double>(0, 2);
    double cy = cameraMatrix_.at<double>(1, 2);

    double x_norm = (undistortedPt.x - cx) / fx;
    double y_norm = (undistortedPt.y - cy) / fy;

    yaw = std::atan(x_norm) * 180.0 / CV_PI;
    pitch = std::atan(y_norm) * 180.0 / CV_PI;
    return true;
}
