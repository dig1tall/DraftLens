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

    /**
     * @brief Перечисление поддерживаемых типов геометрических фигур.
     */
    enum class ShapeType {
        Unknown,                  ///< Неизвестная или неклассифицированная фигура
        ScaleneTriangle,          ///< Произвольный треугольник
        EquilateralTriangle,      ///< Равносторонний треугольник
        RightTriangle,            ///< Прямоугольный треугольник
        Quadrilateral,            ///< Произвольный четырехугольник
        Rectangle,                ///< Прямоугольник
        Square,                   ///< Квадрат
        Polygon,                  ///< Многоугольник
        Ellipse,                  ///< Элипс
        Circle                    ///< Круг
    };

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
     * @brief Основная обработка и подготовка контуров.
     */
    void Processing() override;

    /**
     * @brief Принятие решений и заполнение результатов.
     */
    void DecisionMaking() override;

private:
    /**
     * @brief Преобразует enum ShapeType в строковое представление.
     * @param type Тип фигуры.
     * @return Название фигуры в виде строки.
     */
    static std::string ShapeTypeToString(ShapeType type);

    /**
     * @brief Вычисляет Евклидово расстояние между двумя точками.
     * @param a Первая точка.
     * @param b Вторая точка.
     * @return Евклидово расстояние в пикселях.
     */
    static double getDistance(const cv::Point& a, const cv::Point& b);

    /**
     * @brief Классифицирует треугольник.
     * @param contour Аппроксимированный контур треугольника.
     * @return Определенный тип ShapeType.
     */
    static ShapeType ClassifyTriangle(const std::vector<cv::Point>& contour);

    /**
     * @brief Классифицирует четырехугольник.
     * @param contour Аппроксимированный контур четырехугольника.
     * @return Определенный тип ShapeType.
     */
    static ShapeType ClassifyQuadrilateral(const std::vector<cv::Point>& contour);

    /**
     * @brief Классифицирует многоугольник или же элипс.
     * @param contour Аппроксимированный контур.
     * @return Определенный тип ShapeType.
     */
    static ShapeType ClassifyPolygonOrCurve(const std::vector<cv::Point>& contour);

    /**
     * @brief Приводит размер ядра размытия к допустимому значению.
     * @param k Запрошенный размер ядра (из конфига).
     * @return Допустимый размер ядра: нечётное число >= 1.
     */
    static int NormalizeKernelSize(const int k);

    /**
     * @brief Нормализует пороговые значения для алгоритма Кэнни.
     * @param threshold_low Нижний порог.
     * @param threshold_high Верхний порог.
     * @return Пара нормализованных порогов.
     */
    static std::pair<double, double> NormalizeCannyThreshold(
        const double threshold_low, const double threshold_high);

    std::vector<std::vector<cv::Point>> m_contours; ///< Сырые контуры, найденные на изображении
    std::vector<std::vector<cv::Point>> m_approxContours; ///< Аппроксимированные контуры фигур
    std::vector<cv::Vec4i> m_hierarchy; ///< Иерархия контуров
};