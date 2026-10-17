#include "core/geometry_shape_detector.h"
#include <opencv2/imgproc.hpp>
#include <algorithm>

int GeometryShapeDetector::NormalizeKernelSize(const int k) {
    if (k < 1) return 1;
    if (k % 2 == 0) return k + 1;
    return k;
}

std::pair<double, double> GeometryShapeDetector::NormalizeCannyThreshold(
        const double threshold_low, const double threshold_high) {
    double low  = std::max(0.0, threshold_low);
    double high = std::max(0.0, threshold_high);

    if (low > high) {
        std::swap(low, high);
    }
    return {low, high};
}


void GeometryShapeDetector::ImagePreprocessing() {
    cv::cvtColor(m_image, m_image, cv::COLOR_BGR2GRAY);

    const int kSize = NormalizeKernelSize(config_cv::kBlurKernelSize);
    cv::GaussianBlur(m_image, m_image, cv::Size(kSize,kSize), config_cv::kSigma);
};

void GeometryShapeDetector::Processing() {
    if (config_cv::kUseCanny) {
        const auto [low, high] = NormalizeCannyThreshold(config_cv::kCannyLow,
                                                 config_cv::kCannyHigh);
        cv::Canny(m_image, m_image, low,high, config_cv::kSobelSize, config_cv::kL2gradient);

        const cv::Mat dilateKernel = cv::getStructuringElement(cv::MORPH_RECT,
                             cv::Size(config_cv::kDilateKernelSize,
                            config_cv::kDilateKernelSize));

        cv::dilate(m_image, m_image, dilateKernel,
               cv::Point(-1, -1), config_cv::kDilateIterations);
    }
    else {
        //с инверсией тк фон белый
        cv::threshold(m_image, m_image,
              config_cv::kThresholdValue, config_cv::kThresholdMax,
              cv::THRESH_BINARY_INV);
    }

    cv::findContours(m_image, m_contours, m_hierarchy, config_cv::kFindContourMode, config_cv::kContourApproxMethod);

    m_approxContours.resize(m_contours.size());

    for (size_t i = 0; i < m_contours.size(); ++i) {
        const double epsilon = config_cv::kUseApproxStaticEps
            ? config_cv::kApproxPolyEpsilon
            : config_cv::kApproxPolyEpsilonRatio
                  * cv::arcLength(m_contours[i], config_cv::kApproxPolyClosed);

        cv::approxPolyDP(m_contours[i], m_approxContours[i], epsilon, config_cv::kApproxPolyClosed);
    }

}

void GeometryShapeDetector::DecisionMaking() {}