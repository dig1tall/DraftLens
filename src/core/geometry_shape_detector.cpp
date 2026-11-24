#include "core/geometry_shape_detector.h"
#include <opencv2/imgproc.hpp>
#include <algorithm>
#include "config.h"

void GeometryShapeDetector::imagePreprocessing() {
    cv::cvtColor(m_image, m_image, cv::COLOR_BGR2GRAY);

    const int kSize = normalizeKernelSize(config_cv::kBlurKernelSize);
    cv::GaussianBlur(m_image, m_image, cv::Size(kSize,kSize), config_cv::kSigma);
}

void GeometryShapeDetector::processing() {
    if (config_cv::kUseCanny) {
        const auto [low, high] = normalizeCannyThreshold(config_cv::kCannyLow,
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

void GeometryShapeDetector::decisionMaking() {
    for (size_t i = 0; i < m_approxContours.size(); ++i) {
        const auto& contour = m_approxContours[i];

        if (contour.size() <= 2)
            continue;

        // 1. Площадь и периметр исходного контура (до аппроксимации)
        const double area = std::abs(cv::contourArea(m_contours[i]));
        const double perimeter = cv::arcLength(m_contours[i], true);

        // Отсекаем мелкий шум и контуры с недостаточной площадью
        if (area < config_cv::kMinContourArea) {
            continue;
        }

        // Отсекаем тонкие линии / незамкнутые контуры по компактности
        if (perimeter > 0.0) {
            const double compactness = (4.0 * CV_PI * area) / (perimeter * perimeter);
            if (compactness < config_cv::kMinCompactness) {
                continue;
            }
        }

        // 2. Проверяем заполненность bounding box (Extent) для аппроксимированного контура
        const cv::Rect bbox = cv::boundingRect(contour);
        const double bboxArea = static_cast<double>(bbox.width) * static_cast<double>(bbox.height);
        const double approxArea = std::abs(cv::contourArea(contour));

        if (bboxArea <= 0.0 || (approxArea / bboxArea) < config_cv::kMinExtent) {
            continue;
        }

        ShapeType type{ShapeType::Unknown};

        switch (contour.size()) {
            case 3: type = classifyTriangle(contour);        break;
            case 4: type = classifyQuadrilateral(contour);   break;
            default: type = classifyPolygonOrCurve(contour); break;
        }

        if (type != ShapeType::Unknown) {
            DetectedObject obj;

            obj.object_name = shapeTypeToString(type);
            obj.points = contour;
            obj.bounding_box = bbox;
            m_detectedObjects.push_back(obj);
        }
    }
}

std::string GeometryShapeDetector::shapeTypeToString(const ShapeType type) {
    switch (type) {
        case ShapeType::ScaleneTriangle:        return "Scalene Triangle";
        case ShapeType::EquilateralTriangle:    return "Equilateral Triangle";
        case ShapeType::RightTriangle:          return "Right Triangle";
        case ShapeType::Quadrilateral:          return "Quadrilateral";
        case ShapeType::Rectangle:              return "Rectangle";
        case ShapeType::Square:                 return "Square";
        case ShapeType::Polygon:                return "Polygon";
        case ShapeType::Ellipse:                return "Ellipse";
        case ShapeType::Circle:                 return "Circle";
        case ShapeType::Unknown:
        default:                                return "Unknown Shape";
    }
}

double GeometryShapeDetector::getDistance(const cv::Point& a, const cv::Point& b) {
    return cv::norm(a-b);
}

GeometryShapeDetector::ShapeType GeometryShapeDetector::classifyTriangle(const std::vector<cv::Point>& contour) {
    if (contour.size() != 3) {
        return ShapeType::Unknown;
    }

    std::array<double, 3> sides = {
        getDistance(contour[0], contour[1]),
        getDistance(contour[1], contour[2]),
        getDistance(contour[2], contour[0])
    };
    std::sort(sides.begin(), sides.end());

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

GeometryShapeDetector::ShapeType GeometryShapeDetector::classifyQuadrilateral(const std::vector<cv::Point>& contour) {
    if (contour.size() != 4) {
        return ShapeType::Unknown;
    }

    std::array<double, 4> sides = {
        getDistance(contour[0], contour[1]),
        getDistance(contour[1], contour[2]),
        getDistance(contour[2], contour[3]),
        getDistance(contour[3], contour[0])
    };

    const double avgSide = std::accumulate(sides.begin(), sides.end(), 0.0) / sides.size();
    const double eps = avgSide * config_cv::kQuadrilateralRelTolerance;

    const double d1 = getDistance(contour[0], contour[2]);
    const double d2 = getDistance(contour[1], contour[3]);

    const bool is_rectangle = ((std::abs(d1 - d2) < eps) &&
                         (std::abs(sides[0]-sides[2]) < eps) &&
                         (std::abs(sides[1]-sides[3]) < eps));

    if (is_rectangle) {
        if (sides[0] / sides[1] > config_cv::kSquareToleranceRatio) {
            return ShapeType::Square;
        }
        return ShapeType::Rectangle;
    }

    return ShapeType::Quadrilateral;
}

GeometryShapeDetector::ShapeType GeometryShapeDetector::classifyPolygonOrCurve(const std::vector<cv::Point> &contour) {
    if (contour.size() < 5) {
        return ShapeType::Unknown;
    }

    if (contour.size() >= 7) {
        cv::RotatedRect fitted_ellipse = cv::fitEllipse(contour);

        const double ellipse_area = CV_PI * (fitted_ellipse.size.width / 2.0) * (fitted_ellipse.size.height / 2.0);
        const double contour_area = cv::contourArea(contour);

        if (ellipse_area > 0.0) {
            double area_ratio = contour_area / ellipse_area;

            // Если площадь контура хорошо совпадает с эллипсом (например, > 85%)
            if (std::abs(area_ratio - 1.0) < config_cv::kEllipseAreaTolerance) {
                // Различаем круг и эллипс по соотношению сторон описанного прямоугольника
                double w = fitted_ellipse.size.width;
                double h = fitted_ellipse.size.height;
                double aspect_ratio = std::min(w, h) / std::max(w, h);

                // Если стороны эллипса почти равны — это круг
                if (aspect_ratio > config_cv::kCircleToleranceRatio) {
                    return ShapeType::Circle;
                }
                return ShapeType::Ellipse;
            }
        }
    }

    return ShapeType::Polygon;
}

int GeometryShapeDetector::normalizeKernelSize(const int k) {
    if (k < 1) return 1;
    if (k % 2 == 0) return k + 1;
    return k;
}

std::pair<double, double> GeometryShapeDetector::normalizeCannyThreshold(
        const double threshold_low, const double threshold_high) {
    double low  = std::max(0.0, threshold_low);
    double high = std::max(0.0, threshold_high);

    if (low > high) {
        std::swap(low, high);
    }
    return {low, high};
}