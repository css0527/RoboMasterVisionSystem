#ifndef COORDINATE_TRANSFORM_HPP
#define COORDINATE_TRANSFORM_HPP

#include <opencv2/opencv.hpp>

/**
 * @brief Utility functions for coordinate transformations.
 */
namespace CoordinateTransform {

    /**
     * @brief Converts a single pixel coordinate to relative angles using the pinhole model.
     * @param pixelCoord Input pixel coordinate.
     * @param cameraMatrix Camera intrinsic matrix.
     * @param distCoeffs Distortion coefficients.
     * @param[out] yaw Relative yaw angle in degrees.
     * @param[out] pitch Relative pitch angle in degrees.
     * @return True on success.
     */
    bool pixelToAngles(const cv::Point2f& pixelCoord, const cv::Mat& cameraMatrix, const cv::Mat& distCoeffs, double& yaw, double& pitch);

} // namespace CoordinateTransform

#endif // COORDINATE_TRANSFORM_HPP
