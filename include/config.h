#pragma once

#include <QColor>
#include <opencv2/imgproc.hpp>

/**
 * @brief Настройки и константы для графического интерфейса (GUI).
 */
namespace config_gui {
    inline constexpr int kMinPenWidth = 1; ///< Минимальная толщина кисти
    inline constexpr int kDefaultPenWidth = 10; ///< Толщина кисти по умолчанию
    inline constexpr int kMaxPenWidth = 50; ///< Максимальная толщина кисти

    inline const QColor kDefaultPenColor{Qt::black}; ///< Цвет кисти по умолчанию
    inline constexpr int kDefaultResizeMargin = 128; ///< Запас расширения холста при увеличении границ

    inline constexpr int kMinWindowWidth = 1024; ///< Минимальная ширина окна
    inline constexpr int kMinWindowHeight = 600; ///< Минимальная высота окна

    inline constexpr int kInitialCanvasWidth = 800; ///< Начальная ширина холста
    inline constexpr int kInitialCanvasHeight = 600; ///< Начальная высота холста

    inline constexpr int kDefaultWindowWidth = 1024; ///< Ширина главного окна по умолчанию
    inline constexpr int kDefaultWindowHeight = 768; ///< Высота главного окна по умолчанию

    inline constexpr int kMaxUndoSteps = 10; ///< Максимальное число шагов отмены (Undo)

    inline constexpr int kDetectionPanelInitialWidth = 300; ///< Ширина панели при запуске
    inline constexpr int kDetectionPanelMinWidth = 220; ///< Минимальная ширина в развёрнутом виде
    inline constexpr int kDetectionPanelMaxWidth = 500; ///< Максимальная ширина в развёрнутом виде
    inline constexpr int kDetectionPanelCollapsedWidth = 28; ///< Ширина свёрнутой полоски

    inline constexpr int kDetectionTabWidth = 18; ///< Ширина ярлычка сворачивания
    inline constexpr int kDetectionTabHeight = 64; ///< Высота ярлычка сворачивания

    inline constexpr int kDetectionHeaderHeight = 36; ///< Высота шапки панели
    inline constexpr int kActiveDetectorsMaxHeight = 120; ///< Максимальная высота списка активных детекторов
}

/**
 * @brief Настройки для алгоритмов компьютерного зрения (OpenCV / Core).
 */
namespace config_cv {
    inline constexpr int kBlurKernelSize = 3; ///< Размер ядра гауссова размытия
    inline constexpr double kSigma = 0.0; ///< Сигма гауссова размытия

    inline constexpr bool kUseCanny = true; ///< Использовать детектор границ Canny вместо пороговой бинаризации
    inline constexpr double kCannyLow = 50; ///< Нижний порог чувствительности Canny
    inline constexpr double kCannyHigh = 150; ///< Верхний порог чувствительности Canny
    inline constexpr int kSobelSize = 3; ///< Размер апертуры оператора Собеля для Canny
    inline constexpr bool kL2gradient  = true; ///< Использовать более точную L2-норму градиента в Canny

    inline constexpr int kDilateKernelSize = 3; ///< Размер квадратного ядра дилатации
    inline constexpr int kDilateIterations = 1; ///< Число итераций дилатации для замыкания разрывов

    inline constexpr double kThresholdValue = 250; ///< Порог бинаризации при отключённом Canny
    inline constexpr double kThresholdMax   = 255; ///< Максимальное значение при бинаризации

    inline constexpr cv::RetrievalModes kFindContourMode = cv::RETR_EXTERNAL; ///< Режим поиска контуров
    inline constexpr cv::ContourApproximationModes kContourApproxMethod = cv::CHAIN_APPROX_SIMPLE; ///< Метод сжатия контуров

    inline constexpr bool   kUseApproxStaticEps = false; ///< Использовать фиксированный epsilon вместо доли периметра
    inline constexpr double kApproxPolyEpsilon = 3.0; ///< Фиксированный допуск аппроксимации полигона
    inline constexpr double kApproxPolyEpsilonRatio = 0.02; ///< Доля периметра контура для динамического epsilon
    inline constexpr bool   kApproxPolyClosed = true; ///< Считать аппроксимируемый контур замкнутым

    inline constexpr double kMinContourArea = 150.0; ///< Минимальная площадь контура для отсечения шума и мелких объектов
    inline constexpr double kMinCompactness = 0.05; ///< Минимальная компактность (4*PI*Area / Perimeter^2) для отсечения линий и незамкнутых контуров
    inline constexpr double kMinExtent = 0.10; ///< Минимальная заполненность bounding box (Area / BBoxArea) для отсечения вытянутых/тонких форм

    inline constexpr double kTriangleRelTolerance = 0.20; ///< Относительный допуск для классификации треугольников
    inline constexpr double kQuadrilateralRelTolerance = 0.20; ///< Относительный допуск для классификации четырёхугольников
    inline constexpr double kSquareToleranceRatio = 0.90; ///< Порог отношения сторон для выделения квадрата
    inline constexpr double kEllipseAreaTolerance = 0.15; ///< Максимально допустимое отклонение отношения площадей от 1.0
    inline constexpr double kCircleToleranceRatio = 0.90; ///< Порог отношения осей эллипса для классификации как круг
}