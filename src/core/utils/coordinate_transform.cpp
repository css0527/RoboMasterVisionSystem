#include "core/utils/coordinate_transform.hpp"
#include <cmath>

namespace CoordinateTransform {

    bool pixelToAngles(const cv::Point2f& pixelCoord, const cv::Mat& cameraMatrix, const cv::Mat& distCoeffs, double& yaw, double& pitch) {
        std::vector<cv::Point2f> inPts = {pixelCoord};
        std::vector<cv::Point2f> outPts;

        cv::undistortPoints(inPts, outPts, cameraMatrix, distCoeffs, cv::noArray(), cameraMatrix);

        if (outPts.empty()) return false;

        cv::Point2f undistortedPt = outPts[0];

        double fx = cameraMatrix.at<double>(0, 0);
        double fy = cameraMatrix.at<double>(1, 1);
        double cx = cameraMatrix.at<double>(0, 2);
        double cy = cameraMatrix.at<double>(1, 2);

        double x_norm = (undistortedPt.x - cx) / fx;
        double y_norm = (undistortedPt.y - cy) / fy;

        yaw = std::atan(x_norm) * 180.0 / CV_PI;
        pitch = std::atan(y_norm) * 180.0 / CV_PI;
        return true;
    }

} // namespace CoordinateTransform
