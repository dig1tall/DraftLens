#pragma once

#include <QDialog>
#include <QComboBox>
#include "core/detection_worker.h"

/**
 * @brief Диалоговое окно конфигурации и создания нового детектора.
 * @details Предоставляет пользователю интерфейс для выбора типа детектора
 *          перед его инициализацией и запуском.
 */
class DetectorConfigDialog : public QDialog {
    Q_OBJECT

public:
    /**
     * @brief Конструктор диалогового окна конфигурации детектора.
     * @param parent Родительский виджет.
     */
    explicit DetectorConfigDialog(QWidget *parent = nullptr);

    /**
     * @brief Деструктор по умолчанию.
     */
    ~DetectorConfigDialog() override = default;

    /**
     * @brief Возвращает тип детектора, выбранный пользователем в интерфейсе.
     * @return Значение из перечисления DetectionWorker::DetectorType.
     */
    DetectionWorker::DetectorType getSelectedDetectorType() const;

private:
    QComboBox *m_typeComboBox{nullptr}; ///< Выпадающий список для выбора типа детектора
};