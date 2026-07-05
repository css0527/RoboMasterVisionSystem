#include "core/tracker/roi_predictor.hpp"
#include "core/utils/config_loader.hpp"

ROIPredictor::ROIPredictor(const YAML::Node& config) {
    stretchFactor_ = ConfigLoader::getValue<double>(config["algorithm"]["tracker"], "roi_stretch", 2.0);
    validTracking_ = false;
    lastVelocity_ = cv::Point2f(0, 0);
    lastCenter_ = cv::Point2f(-1, -1);
    frameSize_ = cv::Size(640, 480); // Should be set from camera
}

cv::Rect ROIPredictor::predictROI(const TargetInfo* lastTargetInfo) {
    if (!validTracking_ || !lastTargetInfo) {
        // If no previous target, return full frame or a default ROI
        return cv::Rect(0, 0, frameSize_.width, frameSize_.height);
    }

    cv::Point2f predictedCenter = lastTargetInfo->center + lastVelocity_;
    cv::Rect roi(predictedCenter.x - 50, predictedCenter.y - 50, 100, 100); // Start with a small ROI around prediction
    return expandRect(roi, stretchFactor_);
}

void ROIPredictor::updateTracking(const TargetInfo& currentTargetInfo) {
    cv::Point2f currentCenter = currentTargetInfo.center;
    if (validTracking_) {
        lastVelocity_ = currentCenter - lastCenter_;
    } else {
        lastVelocity_ = cv::Point2f(0, 0);
    }
    lastCenter_ = currentCenter;
    validTracking_ = true;
}

void ROIPredictor::resetTracking() {
    validTracking_ = false;
    lastVelocity_ = cv::Point2f(0, 0);
    lastCenter_ = cv::Point2f(-1, -1);
}

cv::Rect ROIPredictor::expandRect(const cv::Rect& rect, double factor) {
    int w = rect.width;
    int h = rect.height;
    int newW = static_cast<int>(w * factor);
    int newH = static_cast<int>(h * factor);
    int newX = rect.x - (newW - w) / 2;
    int newY = rect.y - (newH - h) / 2;

    // Clamp to image bounds using frameSize_
    newX = std::max(0, newX);
    newY = std::max(0, newY);
    newW = std::min(frameSize_.width - newX, newW);
    newH = std::min(frameSize_.height - newY, newH);

    return cv::Rect(newX, newY, newW, newH);
}
