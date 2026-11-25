#include "core/i_shape_detector.h"

#include <iostream>

void IShapeDetector::engine(const cv::Mat& inputImage) {

    reset();

    m_image = inputImage;

    imagePreprocessing();
    processing();
    decisionMaking();
}

const std::vector<DetectedObject>& IShapeDetector::getDetectedObjects() const{
    return m_detectedObjects;
}

void IShapeDetector::reset() {
    m_detectedObjects.clear();
}