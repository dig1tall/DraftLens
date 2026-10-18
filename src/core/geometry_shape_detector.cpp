#include "core/geometry_shape_detector.h"
#include <opencv2/imgproc.hpp>
#include <algorithm>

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

void GeometryShapeDetector::DecisionMaking() {
    for (size_t i = 0; i < m_approxContours.size(); ++i) {
        const auto& contour = m_approxContours[i];

        if (contour.size() <= 2)
            continue;

        DetectedObject obj;
        ShapeType type{ShapeType::Unknown};

        if (contour.size() == 3) {
            type = ClassifyTriangle(contour);

        }

        if (type != ShapeType::Unknown) {
            obj.object_name = ShapeTypeToString(type);
            obj.points = contour;
            obj.bounding_box = cv::boundingRect(contour);
            m_detectedObjects.push_back(obj);
        }
    }
}

std::string GeometryShapeDetector::ShapeTypeToString(const ShapeType type) {
    switch (type) {
        case ShapeType::ScaleneTriangle:        return "Scalene Triangle";
        case ShapeType::EquilateralTriangle:    return "Equilateral Triangle";
        case ShapeType::RightTriangle:          return "Right Triangle";
        case ShapeType::Quadrilateral:          return "Quadrilateral";
        case ShapeType::Unknown:
        default:                                return "Unknown Shape";
    }
}

double GeometryShapeDetector::getDistance(const cv::Point& a, const cv::Point& b) {
    return cv::norm(a-b);
}

GeometryShapeDetector::ShapeType GeometryShapeDetector::ClassifyTriangle(const std::vector<cv::Point>& contour) {
    if (contour.size() != 3) {
        return ShapeType::Unknown;
    }

    std::array<double, 3> sides = {
        getDistance(contour[0], contour[1]),
        getDistance(contour[1], contour[2]),
        getDistance(contour[2], contour[0])
    };
    std::sort(sides.begin(), sides.end());

    if (sides[0] < 1e-6) {
        return ShapeType::Unknown;
    }

    const double avgSide = std::accumulate(sides.begin(), sides.end(), 0.0) / sides.size();
    const double eps = avgSide * config_cv::kTriangleRelTolerance;

    bool is_equilateral = (std::abs(sides[0] - sides[1]) < eps) && (std::abs(sides[1] - sides[2]) < eps);
    if (is_equilateral) {
        return ShapeType::EquilateralTriangle;
    }

    const double sq_leg_sum = sides[0] * sides[0] + sides[1] * sides[1];
    const double sq_hyp = sides[2] * sides[2];
    bool is_right = std::abs(sq_leg_sum - sq_hyp) < (eps * sides[2]);
    if (is_right) {
        return ShapeType::RightTriangle;
    }

    return ShapeType::ScaleneTriangle;
}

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
