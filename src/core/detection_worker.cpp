#include "core/detection_worker.h"
#include "core/geometry_shape_detector.h"

DetectionWorker::DetectionWorker(DetectorType type, QObject* parent)
    : QObject(parent), m_detectorType(type) {

    switch (m_detectorType) {
        case DetectorType::Geometry: {
            m_detector = std::make_unique<GeometryShapeDetector>();
            break;
        }
        default:
            m_detector = std::make_unique<GeometryShapeDetector>();
            break;
    }
}

void DetectionWorker::StartDetect(const cv::Mat& image) {
    if (image.empty() || !m_detector) {
        emit DetectFinish({});
        return;
    }

    m_detector->engine(image);
    std::vector<DetectedObject> objects = m_detector->getDetectedObjects();

    emit DetectFinish(objects);
}