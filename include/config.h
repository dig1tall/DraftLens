#pragma once

#include <QColor>
#include <opencv2/imgproc.hpp>

/**
 * @brief Настройки и константы для графического интерфейса (GUI).
 */
namespace config_gui {
    inline constexpr int kMinPenWidth = 1;
    inline constexpr int kDefaultPenWidth = 10;
    inline constexpr int kMaxPenWidth = 50;

    inline const QColor kDefaultPenColor{Qt::black};
    inline constexpr int kDefaultResizeMargin = 128;

    inline constexpr int kInitialCanvasWidth = 800;
    inline constexpr int kInitialCanvasHeight = 600;

    inline constexpr int kDefaultWindowWidth = 1024;
    inline constexpr int kDefaultWindowHeight = 768;

    inline constexpr int kMaxUndoSteps = 10;


    inline constexpr int kDetectionPanelInitialWidth   = 300; ///< Ширина при запуске
    inline constexpr int kDetectionPanelMinWidth       = 220; ///< Минимальная ширина в развернутом виде
    inline constexpr int kDetectionPanelMaxWidth       = 500; ///< Максимальная ширина в развернутом виде
    inline constexpr int kDetectionPanelCollapsedWidth = 28;  ///< Ширина свернутой полоски

    inline constexpr int kDetectionTabWidth            = 18;  ///< Ширина ярлычка
    inline constexpr int kDetectionTabHeight           = 64;  ///< Высота ярлычка

    inline constexpr int kDetectionHeaderHeight        = 36;  ///< Высота шапки с заголовком
    inline constexpr int kActiveDetectorsMaxHeight     = 120; ///< Макс. высота списка активных детекторов
}

/**
 * @brief Настройки для алгоритмов компьютерного зрения (OpenCV / Core).
 */
namespace config_cv {
    inline constexpr int kBlurKernelSize = 3;
    inline constexpr double kSigma = 0.0;

    inline constexpr bool kUseCanny = true;
    inline constexpr double kCannyLow = 50;
    inline constexpr double kCannyHigh = 150;
    inline constexpr int kSobelSize = 3;
    inline constexpr bool kL2gradient  = true;

    inline constexpr int kDilateKernelSize = 3;
    inline constexpr int kDilateIterations = 1;

    inline constexpr double kThresholdValue = 250;
    inline constexpr double kThresholdMax   = 255;

    inline constexpr cv::RetrievalModes kFindContourMode = cv::RETR_EXTERNAL;
    inline constexpr cv::ContourApproximationModes kContourApproxMethod = cv::CHAIN_APPROX_SIMPLE;

    inline constexpr bool   kUseApproxStaticEps     = false;
    inline constexpr double kApproxPolyEpsilon      = 3.0;   // px, для статического режима
    inline constexpr double kApproxPolyEpsilonRatio = 0.02;  // доля периметра, для динамического
    inline constexpr bool   kApproxPolyClosed       = true;

    inline constexpr double kMinSideLength = 1e-6;
    inline constexpr double kTriangleRelTolerance = 0.20;
    inline constexpr double kQuadrilateralRelTolerance = 0.20;
    inline constexpr double kSquareToleranceRatio = 0.90;
    inline constexpr double kEllipseAreaTolerance = 0.15;
    inline constexpr double kCircleToleranceRatio = 0.90;
}