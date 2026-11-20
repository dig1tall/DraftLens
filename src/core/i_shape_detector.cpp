#include "core/i_shape_detector.h"

#include <iostream>

void IShapeDetector::engine(const cv::Mat& inputImage) {
    std::cout << "Engine start\n"; //TODO удалить cout

    reset();

    m_image = inputImage;

    imagePreprocessing();
    processing();
    decisionMaking();
    std::cout << "Found " << m_detectedObjects.size() << " obj" << std::endl;//TODO удалить cout
    for (const auto& obj : m_detectedObjects) {
        std::cout << obj.object_name << "\n";
    }
    std::cout << "Engine end\n";//TODO удалить cout
}

const std::vector<DetectedObject>& IShapeDetector::getDetectedObjects() const{
    return m_detectedObjects;
}

void IShapeDetector::reset() {
    m_detectedObjects.clear();
}