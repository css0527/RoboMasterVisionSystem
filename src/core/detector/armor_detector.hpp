#ifndef ARMOR_DETECTOR_HPP
#define ARMOR_DETECTOR_HPP

#include <opencv2/opencv.hpp>
#include <yaml-cpp/yaml.h>
#include <vector>
#include "core/utils/angle_solver.hpp"

/**
 * @brief Detects armor plates in an image.
 */
class ArmorDetector {
public:
    ArmorDetector(const YAML::Node& config);

    /**
     * @brief Detects armor plates in the given image.
     * @param image Input image.
     * @param roi Region of interest to limit search area.
     * @param[out] targetInfos Vector of detected targets.
     * @return True if armor found.
     */
    bool detect(const cv::Mat& image, const cv::Rect& roi, std::vector<TargetInfo>& targetInfos);

private:
    double lightMinRatio_, lightMaxRatio_;
    double lightMinAngle_, lightMaxAngle_;
    double armorAspectRatioMin_, armorAspectRatioMax_;
    double armorStdDevThreshold_;

    cv::Mat preprocessImage(const cv::Mat& image);
    std::vector<cv::RotatedRect> findLights(const cv::Mat& binaryImg);
    std::vector<std::vector<cv::Point2f>> findPossibleArmors(const std::vector<cv::RotatedRect>& lights);
    std::vector<std::vector<cv::Point2f>> filterAndClassifyArmors(const std::vector<std::vector<cv::Point2f>>& candidates, const cv::Mat& image);
    std::string classifyArmorType(const std::vector<cv::Point2f>& vertices, const cv::Mat& image);
};

#endif // ARMOR_DETECTOR_HPP
