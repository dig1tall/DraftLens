#pragma once
#include "i_shape_detector.h"
#include <utility>
#include <string>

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
        Quadrilateral,            ///< Произвольный четырёхугольник
        Rectangle,                ///< Прямоугольник
        Square,                   ///< Квадрат
        Polygon,                  ///< Многоугольник
        Ellipse,                  ///< Эллипс
        Circle                    ///< Круг
    };

    using IShapeDetector::IShapeDetector;

    /**
     * @brief Виртуальный деструктор.
     */
    ~GeometryShapeDetector() override = default;

protected:
    /**
     * @brief Предобработка входного изображения.
     */
    void imagePreprocessing() override;

    /**
     * @brief Основная обработка и подготовка контуров.
     */
    void processing() override;

    /**
     * @brief Принятие решений и заполнение результатов.
     */
    void decisionMaking() override;

private:
    /**
     * @brief Преобразует enum ShapeType в строковое представление.
     * @param type Тип фигуры.
     * @return Название фигуры в виде строки.
     */
    static std::string shapeTypeToString(ShapeType type);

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
    static ShapeType classifyTriangle(const std::vector<cv::Point>& contour);

    /**
     * @brief Классифицирует четырёхугольник.
     * @param contour Аппроксимированный контур четырехугольника.
     * @return Определенный тип ShapeType.
     */
    static ShapeType classifyQuadrilateral(const std::vector<cv::Point>& contour);

    /**
     * @brief Классифицирует многоугольник или кривую замкнутую фигуру.
     * @param contour Аппроксимированный контур.
     * @return Определенный тип ShapeType.
     */
    static ShapeType classifyPolygonOrCurve(const std::vector<cv::Point>& contour);

    /**
     * @brief Приводит размер ядра размытия к допустимому значению.
     * @param k Запрошенный размер ядра (из конфига).
     * @return Допустимый размер ядра: нечётное число >= 1.
     */
    static int normalizeKernelSize(const int k);

    /**
     * @brief Нормализует пороговые значения для алгоритма Кэнни.
     * @param threshold_low Нижний порог.
     * @param threshold_high Верхний порог.
     * @return Пара нормализованных порогов.
     */
    static std::pair<double, double> normalizeCannyThreshold(
        const double threshold_low, const double threshold_high);

    std::vector<std::vector<cv::Point>> m_contours; ///< Сырые контуры, найденные на изображении
    std::vector<std::vector<cv::Point>> m_approxContours; ///< Аппроксимированные контуры фигур
    std::vector<cv::Vec4i> m_hierarchy; ///< Иерархия контуров
};