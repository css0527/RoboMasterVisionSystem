#include "pipeline/main_pipeline.hpp"
#include "core/utils/logger.hpp"
#include <chrono>

MainPipeline::MainPipeline(const YAML::Node& config) : config_(config), running_(false) {
    cameraManager_ = std::make_unique<CameraManager>(config_);
    detector_ = std::make_unique<ArmorDetector>(config_);
    roiPredictor_ = std::make_unique<ROIPredictor>(config_);
    kalmanTracker_ = std::make_unique<SimpleKalmanTracker>(config_);
    angleSolver_ = std::make_unique<AngleSolver>(config_);
    serialComm_ = std::make_unique<SerialProtocol>(config_);
}

MainPipeline::~MainPipeline() {
    stop();
}

bool MainPipeline::initialize() {
    if (!cameraManager_->initialize()) {
        Logger::error("Failed to initialize camera manager.");
        return false;
    }
    if (!serialComm_->connect()) {
        Logger::error("Failed to connect serial protocol.");
        return false;
    }
    Logger::info("Pipeline initialized successfully.");
    return true;
}

void MainPipeline::start() {
    running_ = true;
    producerThread_ = std::thread(&MainPipeline::producerLoop, this);
    consumerThread_ = std::thread(&MainPipeline::consumerLoop, this);
    Logger::info("Pipeline started.");
}

void MainPipeline::stop() {
    running_ = false;
    queueCondVar_.notify_all(); // Wake up consumer if waiting
    if (producerThread_.joinable()) producerThread_.join();
    if (consumerThread_.joinable()) consumerThread_.join();
    serialComm_->disconnect();
    Logger::info("Pipeline stopped.");
}

void MainPipeline::producerLoop() {
    while (running_) {
        cv::Mat frame = cameraManager_->readFrame();
        if (frame.empty()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1)); // Brief pause if no frame
            continue;
        }

        {
            std::lock_guard<std::mutex> lock(queueMutex_);
            if (imgQueue_.size() < 2) { // Prevent excessive buildup
                imgQueue_.push(frame.clone());
            }
        }
        queueCondVar_.notify_one();
    }
}

void MainPipeline::consumerLoop() {
    while (running_) {
        cv::Mat frame;
        {
            std::unique_lock<std::mutex> lock(queueMutex_);
            queueCondVar_.wait(lock, [this]{ return !imgQueue_.empty() || !running_; });
            if (!running_ && imgQueue_.empty()) break;
            frame = imgQueue_.front();
            imgQueue_.pop();
        }

        if (!frame.empty()) {
            processFrame(frame);
        }
    }
}

void MainPipeline::processFrame(const cv::Mat& frame) {
    TargetInfo currentTargetInfo;
    std::vector<TargetInfo> detectedTargets;

    cv::Rect roi;
    {
        std::lock_guard<std::mutex> lock(targetInfoMutex_);
        roi = roiPredictor_->predictROI(&lastTargetInfo_);
    }

    if (detector_->detect(frame, roi, detectedTargets) && !detectedTargets.empty()) {
        // For simplicity, take the first detected target
        currentTargetInfo = detectedTargets[0];

        // --- Use AngleSolver to get precise angles ---
        TargetInfo solvedTargetInfo;
        if (angleSolver_->solveArmorPose(currentTargetInfo.vertices, currentTargetInfo.type, solvedTargetInfo)) {
            // --- Use Kalman Tracker for Prediction ---
            kalmanTracker_->predict();
            kalmanTracker_->update(cv::Point2f(solvedTargetInfo.yaw, solvedTargetInfo.pitch));

            // Get predicted angles for the *next* frame/command cycle
            cv::Vec4d predictedState = kalmanTracker_->getPredictedState(1);
            double predYaw = predictedState[0];
            double predPitch = predictedState[1];

            // Send *predicted* angles via serial
            ErrorCode sendResult = serialComm_->sendYawPitchCmd(predYaw, predPitch);
            if (sendResult != ErrorCode::OJBK) {
                Logger::warning("Serial send failed with code: " + std::to_string(static_cast<int>(sendResult)));
            } else {
                Logger::debug("Cmd: Raw Yaw/Pitch=(" + std::to_string(solvedTargetInfo.yaw) + ", " + std::to_string(solvedTargetInfo.pitch) +
                              "), Pred Yaw/Pitch=(" + std::to_string(predYaw) + ", " + std::to_string(predPitch) + ")");
            }

            // Update predictor and store last target
            {
                std::lock_guard<std::mutex> lock(targetInfoMutex_);
                roiPredictor_->updateTracking(currentTargetInfo);
                lastTargetInfo_ = currentTargetInfo;
            }
        } else {
            // Handle PnP failure, maybe use single point or reset tracker
            Logger::warning("Angle solver failed for detected target.");
            kalmanTracker_->reset();
            {
                std::lock_guard<std::mutex> lock(targetInfoMutex_);
                roiPredictor_->resetTracking();
            }
        }
    } else {
        // No target found
        kalmanTracker_->predict(); // Still predict to maintain state
        {
            std::lock_guard<std::mutex> lock(targetInfoMutex_);
            roiPredictor_->resetTracking();
        }
        // Optionally send a "no target" command
    }

    // Check for feedback occasionally (in a real system, this might run on its own thread or be integrated differently)
    auto feedback = serialComm_->getLatestFeedback();
    if (feedback) {
        Logger::debug("Gimbal Feedback: Task=" + std::to_string(static_cast<int>(feedback->task_mode)) + ", HP=" + std::to_string(feedback->remain_hp));
    }
}
