#pragma once
#include "i_shape_detector.h"
#include <utility>


/**
 * @brief Детектор геометрических фигур.
 * @details Реализует конкретный пайплайн обнаружения геометрических объектов
 *          на основе алгоритмов OpenCV (предобработка, поиск контуров, анализ и классификация).
 */
class GeometryShapeDetector: public IShapeDetector {
public:
    using IShapeDetector::IShapeDetector;

    /**
     * @brief Виртуальный деструктор.
     */
    ~GeometryShapeDetector() override = default;

protected:
    /**
     * @brief Предобработка входного изображения (например, перевод в оттенки серого, размытие, фильтрация Кэнни).
     */
    void ImagePreprocessing() override;

    /**
     * @brief Основная обработка и поиск признаков (например, поиск контуров методом findContours).
     */
    void Processing() override;

    /**
     * @brief Принятие решений, аппроксимация контуров и заполнение результатов.
     */
    void DecisionMaking() override;

private:
    /**
     * @brief Приводит размер ядра размытия к допустимому значению.
     *
     * @param k Запрошенный размер ядра (из конфига).
     * @return Допустимый размер ядра: нечётное число >= 1.
     */
    static int NormalizeKernelSize(const int k);

    static std::pair<double, double> GeometryShapeDetector::NormalizeCannyThreshold(
        const double threshold_low, const double threshold_high);

    std::vector<std::vector<cv::Point>> m_contours; ///< Сырые контуры, найденные на изображении
    std::vector<std::vector<cv::Point>> m_approxContours; ///< Аппроксимированные контуры фигур

};