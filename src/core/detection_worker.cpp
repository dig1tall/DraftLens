#include "core/detection_worker.h"
#include "core/geometry_shape_detector.h"

DetectionWorker::DetectionWorker(DetectorType type, QObject* parent): QObject(parent), m_detectorType(type) {}

void DetectionWorker::StartDetect(const cv::Mat& image) {
    if (image.empty()) {
        emit DetectFinish({});
        return;
    }

    std::unique_ptr<IShapeDetector> detector = nullptr;

    switch (m_detectorType) {
        case DetectorType::Geometry: {
            detector = std::make_unique<GeometryShapeDetector>(); break;
        }
        default:
            detector = std::make_unique<GeometryShapeDetector>(); break;
    }

    detector->Engine(image);
    std::vector<DetectedObject> objects = detector->getDetectedObjects();

    emit DetectFinish(objects);
}