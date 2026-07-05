#include "core/camera/camera_manager.hpp"
#include "core/utils/config_loader.hpp"
#include "core/utils/logger.hpp"

CameraManager::CameraManager(const YAML::Node& config) {
    deviceId_ = ConfigLoader::getValue<int>(config["camera"], "device_id", 0);
    resolution_.width = ConfigLoader::getValue<int>(config["camera"], "width", 640);
    resolution_.height = ConfigLoader::getValue<int>(config["camera"], "height", 480);
    fps_ = ConfigLoader::getValue<double>(config["camera"], "fps", 30.0);
    calibrationFile_ = ConfigLoader::getValue<std::string>(config["camera"], "calibration_file", "");
}

CameraManager::~CameraManager() {
    if (cap_ && cap_->isOpened()) {
        cap_->release();
    }
}

bool CameraManager::initialize() {
    cap_ = std::make_unique<cv::VideoCapture>(deviceId_);
    if (!cap_ || !cap_->isOpened()) {
        Logger::error("Could not open camera device: " + std::to_string(deviceId_));
        return false;
    }

    cap_->set(cv::CAP_PROP_FRAME_WIDTH, resolution_.width);
    cap_->set(cv::CAP_PROP_FRAME_HEIGHT, resolution_.height);
    cap_->set(cv::CAP_PROP_FPS, fps_);

    if (!calibrationFile_.empty()) {
        if (!loadCalibration()) {
            Logger::warning("Could not load calibration file: " + calibrationFile_);
        }
    }

    Logger::info("Camera initialized: ID=" + std::to_string(deviceId_) + ", Resolution=" + std::to_string(resolution_.width) + "x" + std::to_string(resolution_.height));
    return true;
}

cv::Mat CameraManager::readFrame() {
    cv::Mat frame;
    if (cap_ && cap_->read(frame)) {
        return frame;
    }
    return cv::Mat(); // Return empty Mat on failure
}

bool CameraManager::isOpened() const {
    return cap_ && cap_->isOpened();
}


bool CameraManager::loadCalibration() {
    std::string calibFile = ConfigLoader::getValue<std::string>(config_["camera"], "calibration_file", ""); // Get filename from config
    if (calibFile.empty()) {
        Logger::warning("No calibration file specified in config.");
        return false;
    }
    cv::FileStorage fs(calibFile, cv::FileStorage::READ);
    if (!fs.isOpened()) {
        Logger::error("Could not open calibration file: " + calibFile);
        return false;
    }
    fs["camera_matrix"] >> cameraMatrix_;
    fs["distortion_coefficients"] >> distCoeffs_;
    fs.release();
    return !cameraMatrix_.empty() && !distCoeffs_.empty();
}

// In constructor or initialize, call this after loading config_
if (!loadCalibration()) {
    Logger::warning("Could not load camera calibration parameters.");
    // Optionally set some defaults or fail gracefully
}
