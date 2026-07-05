#ifndef MAIN_PIPELINE_HPP
#define MAIN_PIPELINE_HPP

#include <thread>
#include <atomic>
#include <memory>
#include <queue>
#include <yaml-cpp/yaml.h>
#include "core/camera/camera_manager.hpp"
#include "core/detector/armor_detector.hpp"
#include "core/tracker/roi_predictor.hpp"
#include "core/tracker/kalman_tracker.hpp"
#include "core/utils/angle_solver.hpp"
#include "hardware/serial_protocol.hpp"

/**
 * @brief Main pipeline orchestrating the auto-aim process.
 */
class MainPipeline {
public:
    MainPipeline(const YAML::Node& config);
    ~MainPipeline();

    bool initialize();
    void start();
    void stop();

private:
    YAML::Node config_;
    std::atomic<bool> running_;
    std::thread producerThread_;
    std::thread consumerThread_;

    std::unique_ptr<CameraManager> cameraManager_;
    std::unique_ptr<ArmorDetector> detector_;
    std::unique_ptr<ROIPredictor> roiPredictor_;
    std::unique_ptr<SimpleKalmanTracker> kalmanTracker_;
    std::unique_ptr<AngleSolver> angleSolver_;
    std::unique_ptr<SerialProtocol> serialComm_;

    std::queue<cv::Mat> imgQueue_;
    mutable std::mutex queueMutex_;
    mutable std::condition_variable queueCondVar_;
    TargetInfo lastTargetInfo_;
    mutable std::mutex targetInfoMutex_;

    void producerLoop();
    void consumerLoop();
    void processFrame(const cv::Mat& frame);
};

#endif // MAIN_PIPELINE_HPP
