#include "gui/detector_config_dialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QDialogButtonBox>

DetectorConfigDialog::DetectorConfigDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Create Detector");
    resize(300, 150);

    auto *layout = new QVBoxLayout(this);

    // Выбор типа детектора
    auto *formLayout = new QHBoxLayout();
    formLayout->addWidget(new QLabel("Detector Type:", this));

    m_typeComboBox = new QComboBox(this);
    m_typeComboBox->addItem("Geometry Detector", static_cast<int>(DetectionWorker::DetectorType::Geometry));
    
    formLayout->addWidget(m_typeComboBox);
    layout->addLayout(formLayout);

    auto *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    
    layout->addWidget(buttonBox);
}

DetectionWorker::DetectorType DetectorConfigDialog::getSelectedDetectorType() const {
    int data = m_typeComboBox->currentData().toInt();
    return static_cast<DetectionWorker::DetectorType>(data);
}