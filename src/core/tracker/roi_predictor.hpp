#ifndef ROI_PREDICTOR_HPP
#define ROI_PREDICTOR_HPP

#include <opencv2/opencv.hpp>
#include <yaml-cpp/yaml.h>
#include "core/utils/angle_solver.hpp" // For TargetInfo

/**
 * @brief Predicts the next Region of Interest (ROI) based on previous target location.
 */
class ROIPredictor {
public:
    ROIPredictor(const YAML::Node& config);

    /**
     * @brief Predicts the ROI for the next frame based on the last known target.
     * @param lastTargetInfo Information about the target from the previous frame.
     * @return Predicted ROI.
     */
    cv::Rect predictROI(const TargetInfo* lastTargetInfo);

    /**
     * @brief Updates internal state based on the current target found.
     * @param currentTargetInfo Information about the target found in the current frame.
     */
    void updateTracking(const TargetInfo& currentTargetInfo);

    /**
     * @brief Resets the tracker's state.
     */
    void resetTracking();

private:
    double stretchFactor_;
    cv::Point2f lastVelocity_; // Pixels per frame
    cv::Point2f lastCenter_;
    bool validTracking_;
    cv::Size frameSize_;

    cv::Rect expandRect(const cv::Rect& rect, double factor);
};

#endif // ROI_PREDICTOR_HPP
