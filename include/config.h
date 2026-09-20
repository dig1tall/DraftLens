#pragma once

#include <QColor>

/**
 * @brief Настройки и константы для графического интерфейса (GUI).
 */
namespace config_gui {
    inline constexpr int kDefaultPenWidth = 3;
    inline const QColor kDefaultPenColor{Qt::black};
    inline constexpr int kDefaultResizeMargin = 128;

    inline constexpr int kInitialCanvasWidth = 800;
    inline constexpr int kInitialCanvasHeight = 600;
}

/**
 * @brief Настройки для алгоритмов компьютерного зрения (OpenCV / Core).
 */
namespace config_cv {}