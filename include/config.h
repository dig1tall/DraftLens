#pragma once

#include <QColor>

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
}

/**
 * @brief Настройки для алгоритмов компьютерного зрения (OpenCV / Core).
 */
namespace config_cv {
    inline constexpr unsigned kStartObjectId = 0;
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
}