#pragma once

#include <QObject>
#include <opencv2/core.hpp>
#include <vector>
#include "core/i_shape_detector.h"


class DetectionWorker: public QObject {
    Q_OBJECT
public:
    enum class DetectorType {
        Geometry,
        //NeuralNetwork
    };

    explicit DetectionWorker(DetectorType type, QObject* parent = nullptr);

    ~DetectionWorker() = default;

public slots:
    /**
     * @brief Слот для запуска обработки изображения в фоновом потоке.
     * @param image Матрица изображения для анализа.
     */
    void StartDetect(const cv::Mat& image);

signals:
    /**
     * @brief Сигнал, отправляемый в главный поток после завершения анализа.
     * @param objects Список найденных объектов.
     */
    void DetectFinish(const std::vector<DetectedObject>& objects);

private:
    DetectorType m_detectorType;
    std::unique_ptr<IShapeDetector> m_detector{nullptr}; ///< Постоянный экземпляр детектора
};