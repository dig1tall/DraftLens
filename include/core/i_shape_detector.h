#pragma once

#include <string>
#include <vector>
#include <opencv2/core.hpp>

/**
 * @brief Структура для хранения информации об обнаруженном объекте.
 */
struct DetectedObject {
    std::string object_name; ///< Имя/класс распознанного объекта
    std::vector<cv::Point> points; ///< Ключевые точки объекта
    cv::Rect bounding_box; ///< Ограничивающий прямоугольник
};

/**
 * @brief Базовый класс детекторов объектов.
 * @details Реализует общий пайплайн обработки через шаблонный метод engine().
 */
class IShapeDetector {
public:
    /**
     * @brief Конструктор по умолчанию.
     */
    IShapeDetector() = default;

    /**
     * @brief Виртуальный деструктор.
     */
    virtual ~IShapeDetector() = default;

    /**
     * @brief Главный метод запуска пайплайна обработки изображения.
     * @param inputImage Входное матричное изображение.
     */
    virtual void engine(const cv::Mat& inputImage);

    /**
     * @brief Возвращает список обнаруженных на изображении объектов.
     * @return Константная ссылка на вектор объектов.
     */
    virtual const std::vector<DetectedObject>& getDetectedObjects() const;

    /**
     * @brief Сбрасывает внутреннее состояние и результаты детектора.
     */
    virtual void reset();


protected:
    /**
     * @brief Предобработка изображения.
     */
    virtual void imagePreprocessing() = 0;

    /**
     * @brief Основная обработка и поиск признаков.
     */
    virtual void processing() = 0;

    /**
     * @brief Принятие решений и классификация.
     */
    virtual void decisionMaking() = 0;

    cv::Mat m_image; ///< Текущее обрабатываемое изображение
    std::vector<DetectedObject> m_detectedObjects; ///< Результаты обнаружения
};