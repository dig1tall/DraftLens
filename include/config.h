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
    inline constexpr unsigned startObjectId = 0;
}