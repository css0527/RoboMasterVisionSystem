#ifndef KALMAN_TRACKER_HPP
#define KALMAN_TRACKER_HPP

#include <opencv2/opencv.hpp>
#include <yaml-cpp/yaml.h>

/**
 * @brief A simplified Kalman Filter for tracking 2D angular state (yaw, pitch) and velocities.
 * State Vector: [yaw, pitch, yaw_dot, pitch_dot]
 */
class SimpleKalmanTracker {
public:
    SimpleKalmanTracker(const YAML::Node& config);

    /**
     * @brief Performs the prediction step.
     */
    void predict();

    /**
     * @brief Performs the update step with a new measurement.
     * @param measurement [yaw, pitch] angles.
     */
    void update(const cv::Point2f& measurement);

    /**
     * @brief Gets the current estimated state.
     * @return [yaw, pitch, yaw_dot, pitch_dot].
     */
    cv::Vec4d getState() const;

    /**
     * @brief Predicts the state `steps_ahead` into the future.
     * @param steps_ahead Number of steps ahead.
     * @return Predicted state [pred_yaw, pred_pitch, pred_yaw_dot, pred_pitch_dot].
     */
    cv::Vec4d getPredictedState(int steps_ahead = 1) const;

    /**
     * @brief Resets the filter state.
     */
    void reset();

private:
    cv::KalmanFilter kf_;
    cv::Mat_<float> measurement_;
    double dt_;
    double processNoiseStd_;
    double measurementNoiseStd_;

    void initializeFilter();
};

#endif // KALMAN_TRACKER_HPP
