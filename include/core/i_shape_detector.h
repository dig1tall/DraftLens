#pragma once

#include "config.h"

#include <string>
#include <vector>
#include <opencv2/core.hpp>

/**
 * @brief Структура для хранения информации об обнаруженном объекте.
 */
struct DetectedObject {
    std::string object_name; ///< Имя или класс распознанного объекта
    std::vector<cv::Point> points; ///< Ключевые точки или контур объекта
    cv::Rect bounding_box; ///< Ограничивающий прямоугольник
};

/**
 * @brief Абстрактный базовый интерфейс для всех детекторов объектов.
 * @details Задает единый контракт пайплайна обработки изображений и управления состоянием.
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
    virtual void Engine(const cv::Mat& inputImage) = 0;

    /**
     * @brief Возвращает список обнаруженных на изображении объектов.
     * @return Константная ссылка на вектор объектов.
     */
    virtual const std::vector<DetectedObject>& getDetectedObjects() const = 0;

    /**
     * @brief Устанавливает режим активности детектора.
     * @param mode Флаг активности.
     */
    virtual void setMode(bool mode) = 0;

    /**
     * @brief Проверяет, активен ли детектор в текущий момент.
     * @return true, если детектор активен; иначе false.
     */
    virtual bool isActive() const = 0;

    /**
     * @brief Сбрасывает внутреннее состояние и результаты детектора.
     */
    virtual void reset() = 0;


protected:
    /**
     * @brief Предобработка изображения.
     */
    virtual void ImagePreprocessing() = 0;

    /**
     * @brief Основная обработка и поиск признаков.
     */
    virtual void Processing() = 0;

    /**
     * @brief Принятие решений и классификация.
     */
    virtual void DecisionMaking() = 0;

    cv::Mat m_image; ///< Текущее обрабатываемое изображение
    std::vector<DetectedObject> m_detectedObjects; ///< Результаты обнаружения
    bool m_isActive{true}; ///< Флаг активности детектора
    inline static unsigned id = config_cv::startObjectId; ///< Статический генератор ID объектов
};