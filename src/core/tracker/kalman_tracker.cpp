#include "core/tracker/kalman_tracker.hpp"
#include "core/utils/config_loader.hpp"
#include <iostream>

SimpleKalmanTracker::SimpleKalmanTracker(const YAML::Node& config) {
    dt_ = 1.0 / ConfigLoader::getValue<double>(config["camera"], "fps", 30.0);
    processNoiseStd_ = ConfigLoader::getValue<double>(config["algorithm"]["prediction"], "process_noise_std", 0.1);
    measurementNoiseStd_ = ConfigLoader::getValue<double>(config["algorithm"]["prediction"], "measurement_noise_std", 0.5);
    measurement_ = cv::Mat_<float>::zeros(2, 1);
    initializeFilter();
}

void SimpleKalmanTracker::initializeFilter() {
    int nStates = 4; // [yaw, pitch, yaw_dot, pitch_dot]
    int nMeasure = 2; // [yaw, pitch]

    kf_.init(nStates, nMeasure, 0, CV_32F);

    // Transition matrix (Constant Velocity Model)
    kf_.transitionMatrix = (cv::Mat_<float>(4, 4) <<
        1, 0, dt_, 0,
        0, 1, 0, dt_,
        0, 0, 1, 0,
        0, 0, 0, 1);

    // Measurement matrix
    setIdentity(kf_.measurementMatrix);

    // Process noise covariance matrix Q
    float dt_sq = dt_ * dt_;
    float dt_cu = dt_sq * dt_;
    float dt_qu = dt_sq * dt_sq;
    float q_scalar = processNoiseStd_ * processNoiseStd_;
    kf_.processNoiseCov = (cv::Mat_<float>(4, 4) <<
        dt_qu/4*q_scalar, 0,              dt_cu/2*q_scalar, 0,
        0,              dt_qu/4*q_scalar, 0,              dt_cu/2*q_scalar,
        dt_cu/2*q_scalar, 0,              dt_sq*q_scalar,   0,
        0,              dt_cu/2*q_scalar, 0,              dt_sq*q_scalar);

    // Measurement noise covariance matrix R
    float r_scalar = measurementNoiseStd_ * measurementNoiseStd_;
    setIdentity(kf_.measurementNoiseCov, cv::Scalar(r_scalar));

    // Error covariance matrix P
    setIdentity(kf_.errorCovPost, cv::Scalar(100));
}

void SimpleKalmanTracker::predict() {
    cv::Mat prediction = kf_.predict();
}

void SimpleKalmanTracker::update(const cv::Point2f& measurement) {
    measurement_(0) = measurement.x;
    measurement_(1) = measurement.y;
    kf_.correct(measurement_);
}

cv::Vec4d SimpleKalmanTracker::getState() const {
    return cv::Vec4d(kf_.statePost.at<float>(0), kf_.statePost.at<float>(1), kf_.statePost.at<float>(2), kf_.statePost.at<float>(3));
}

cv::Vec4d SimpleKalmanTracker::getPredictedState(int steps_ahead) const {
    cv::Mat currentState = kf_.statePost.clone();
    cv::Mat futureState = currentState.clone();
    float future_dt = dt_ * steps_ahead;

    futureState.at<float>(0) += future_dt * currentState.at<float>(2); // pred_yaw = curr_yaw + dt * curr_yaw_dot
    futureState.at<float>(1) += future_dt * currentState.at<float>(3); // pred_pitch = curr_pitch + dt * curr_pitch_dot
    // Velocities remain unchanged in constant velocity model
    return cv::Vec4d(futureState.at<float>(0), futureState.at<float>(1), futureState.at<float>(2), futureState.at<float>(3));
}

void SimpleKalmanTracker::reset() {
    kf_.statePost = cv::Mat_<float>::zeros(4, 1);
    setIdentity(kf_.errorCovPost, cv::Scalar(100));
}
