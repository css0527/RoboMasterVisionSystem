#include "core/detector/armor_detector.hpp"
#include "core/utils/config_loader.hpp"
#include "core/utils/logger.hpp"
#include <algorithm>
#include <cmath>

ArmorDetector::ArmorDetector(const YAML::Node& config) {
    lightMinRatio_ = ConfigLoader::getValue<double>(config["algorithm"]["detector"], "light_min_ratio", 0.1);
    lightMaxRatio_ = ConfigLoader::getValue<double>(config["algorithm"]["detector"], "light_max_ratio", 10.0);
    lightMinAngle_ = ConfigLoader::getValue<double>(config["algorithm"]["detector"], "light_min_angle", 0.0);
    lightMaxAngle_ = ConfigLoader::getValue<double>(config["algorithm"]["detector"], "light_max_angle", 45.0);
    armorAspectRatioMin_ = ConfigLoader::getValue<double>(config["algorithm"]["detector"], "armor_aspect_ratio_min", 1.0);
    armorAspectRatioMax_ = ConfigLoader::getValue<double>(config["algorithm"]["detector"], "armor_aspect_ratio_max", 3.0);
    armorStdDevThreshold_ = ConfigLoader::getValue<double>(config["algorithm"]["detector"], "armor_std_dev_threshold", 20.0);
}

bool ArmorDetector::detect(const cv::Mat& image, const cv::Rect& roi, std::vector<TargetInfo>& targetInfos) {
    cv::Mat roiImage = image(roi);
    cv::Mat preprocessed = preprocessImage(roiImage);

    std::vector<cv::RotatedRect> lights = findLights(preprocessed);
    std::vector<std::vector<cv::Point2f>> possibleArmors = findPossibleArmors(lights);

    // Adjust coordinates back to full image space
    for (auto& armor : possibleArmors) {
        for (auto& pt : armor) {
            pt.x += roi.x;
            pt.y += roi.y;
        }
    }

    std::vector<std::vector<cv::Point2f>> finalCandidates = filterAndClassifyArmors(possibleArmors, image);

    targetInfos.clear();
    for (const auto& candidate : finalCandidates) {
        TargetInfo info;
        info.vertices = candidate;
        info.type = classifyArmorType(candidate, image);
        // Calculate center
        info.center = cv::Point2f(
            (candidate[0].x + candidate[1].x + candidate[2].x + candidate[3].x) / 4.0f,
            (candidate[0].y + candidate[1].y + candidate[2].y + candidate[3].y) / 4.0f
        );
        targetInfos.push_back(info);
    }

    return !targetInfos.empty();
}

cv::Mat ArmorDetector::preprocessImage(const cv::Mat& image) {
    cv::Mat gray, binary;
    cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    cv::threshold(gray, binary, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
    return binary;
}

std::vector<cv::RotatedRect> ArmorDetector::findLights(const cv::Mat& binaryImg) {
    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;
    cv::findContours(binaryImg, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    std::vector<cv::RotatedRect> lights;
    for (const auto& contour : contours) {
        if (contour.size() < 5) continue; // Too small to fit ellipse

        cv::RotatedRect rect = cv::fitEllipse(contour);
        double aspectRatio = std::min(rect.size.width, rect.size.height) / std::max(rect.size.width, rect.size.height);
        double angle = std::abs(rect.angle); // Angle of the major axis

        if (aspectRatio > lightMinRatio_ && aspectRatio < lightMaxRatio_ &&
            angle > lightMinAngle_ && angle < lightMaxAngle_) {
            lights.push_back(rect);
        }
    }
    return lights;
}

std::vector<std::vector<cv::Point2f>> ArmorDetector::findPossibleArmors(const std::vector<cv::RotatedRect>& lights) {
    std::vector<std::vector<cv::Point2f>> possibleArmors;
    // Logic to pair lights based on angle, aspect ratio, and relative position
    // This is a simplified version; real logic is more complex.
    for (size_t i = 0; i < lights.size(); ++i) {
        for (size_t j = i + 1; j < lights.size(); ++j) {
            cv::Point2f center1 = lights[i].center;
            cv::Point2f center2 = lights[j].center;
            double dx = center2.x - center1.x;
            double dy = center2.y - center1.y;
            double distance = std::sqrt(dx*dx + dy*dy);
            double angleBetween = std::atan2(dy, dx) * 180.0 / CV_PI;

            // Check if lights are parallel and appropriate distance apart
            // This check is highly simplified.
            if (std::abs(lights[i].angle - lights[j].angle) < 10.0 && distance > 20 && distance < 200) {
                // Form a potential armor rectangle
                cv::Point2f center = (center1 + center2) * 0.5;
                double width = distance;
                double height = std::max(lights[i].size.height, lights[j].size.height);
                cv::Size2f size(width, height);
                cv::RotatedRect armorRect(center, size, angleBetween);
                std::vector<cv::Point2f> vertices;
                cv::boxPoints(armorRect, vertices);
                possibleArmors.push_back(vertices);
            }
        }
    }
    return possibleArmors;
}

std::vector<std::vector<cv::Point2f>> ArmorDetector::filterAndClassifyArmors(const std::vector<std::vector<cv::Point2f>>& candidates, const cv::Mat& image) {
    std::vector<std::vector<cv::Point2f>> filtered;
    for (const auto& candidate : candidates) {
        // Calculate bounding box and aspect ratio
        cv::Rect bbox = cv::boundingRect(candidate);
        double aspectRatio = static_cast<double>(bbox.width) / bbox.height;

        if (aspectRatio >= armorAspectRatioMin_ && aspectRatio <= armorAspectRatioMax_) {
            // Check color/std dev inside the region
            cv::Mat mask = cv::Mat::zeros(image.size(), CV_8UC1);
            cv::fillConvexPoly(mask, candidate, cv::Scalar(255));
            cv::Scalar mean, stdDev;
            cv::meanStdDev(image, mean, stdDev, mask);

            if (stdDev[0] < armorStdDevThreshold_) { // Assuming grayscale or checking first channel
                filtered.push_back(candidate);
            }
        }
    }
    return filtered;
}

std::string ArmorDetector::classifyArmorType(const std::vector<cv::Point2f>& vertices, const cv::Mat& image) {
    // Simple classification based on bounding box size or other features
    // This is a placeholder for more sophisticated logic
    cv::Rect bbox = cv::boundingRect(vertices);
    double size = bbox.width * bbox.height;
    return (size > 10000) ? "big" : "small"; // Threshold is arbitrary
}
