#include "core/i_shape_detector.h"
#include "config.h"

void IShapeDetector::Engine(const cv::Mat& inputImage) {
    if (!m_isActive) {
        return;
    }
    m_image = inputImage;

    ImagePreprocessing();
    Processing();
    DecisionMaking();
    //отправка сигнала то что пора запросить инфу, о объектах
}

const std::vector<DetectedObject>& IShapeDetector::getDetectedObjects() const{
    return m_detectedObjects;
}

void IShapeDetector::setMode(const bool mode) {
    m_isActive = mode;
}

bool IShapeDetector::isActive() const {
    return m_isActive;
}

void IShapeDetector::reset() {
    m_detectedObjects.clear();
    resetID();
}

void IShapeDetector::resetID() {
    id = config_cv::startObjectId;
}