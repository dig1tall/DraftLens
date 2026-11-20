#pragma once

#include <QObject>
#include <opencv2/core.hpp>
#include <vector>
#include "core/i_shape_detector.h"
#include <memory>

/**
 * @brief Рабочий объект для выполнения детекции фигур в отдельном потоке.
 * @details Инкапсулирует экземпляр детектора и запускает обработку изображения
 * по сигналу/вызову из главного потока без блокировки интерфейса.
 */
class DetectionWorker: public QObject {
    Q_OBJECT
public:
    /**
     * @brief Доступные типы детекторов.
     */
    enum class DetectorType {
        Geometry, ///< Детектор геометрических фигур
        //NeuralNetwork
    };

    /**
     * @brief Конструктор рабочего объекта.
     * @param type Выбранный тип детектора.
     * @param parent Родительский QObject (по умолчанию nullptr).
     */
    explicit DetectionWorker(DetectorType type, QObject* parent = nullptr);

    /**
     * @brief Деструктор по умолчанию.
     */
    ~DetectionWorker() = default;

public slots:
    /**
     * @brief Слот для запуска обработки изображения в фоновом потоке.
     * @param image Матрица изображения для анализа.
     */
    void StartDetect(const cv::Mat& image);

signals:
    /**
     * @brief Сигнал, отправляемый в главный поток, после завершения анализа.
     * @param objects Список найденных объектов.
     */
    void DetectFinish(const std::vector<DetectedObject>& objects);

private:
    DetectorType m_detectorType; ///< Выбранный тип детектора
    std::unique_ptr<IShapeDetector> m_detector{nullptr}; ///< Экземпляр детектора
};