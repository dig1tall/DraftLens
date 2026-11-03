#include "core/i_shape_detector.h"

#include <iostream>

#include "config.h"

void IShapeDetector::Engine(const cv::Mat& inputImage) {
    std::cout << "Engine start\n";
    if (!m_isActive) {
        return;
    }
    m_image = inputImage;

    ImagePreprocessing();
    Processing();
    DecisionMaking();
    std::cout << "Engine end\n";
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
}