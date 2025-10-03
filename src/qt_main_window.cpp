#include <QGridLayout>
#include <QString>
#include "qt_main_window.hpp"
#include "forward_kinematics.hpp"

MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {
    auto* layout = new QGridLayout(this);
    const QString joint_names[6] = {"Joint 0", "Joint 1", "Joint 2", "Joint 3", "Joint 4", "Joint 5"};
    const double defaults[6] = {15.0, -50.0, -60.0, 95.0, 50.0, 0.0};
    for(int i = 0; i < 6; ++i) {
        QLabel* label = new QLabel(joint_names[i], this);
        layout->addWidget(label, i + 1, 0);
        spins[i] = new QDoubleSpinBox(this);
        spins[i]->setRange(-360.0, 360.0);
        spins[i]->setDecimals(2);
        spins[i]->setValue(defaults[i]);
        layout->addWidget(spins[i], i + 1, 1);
    }
    compute_button = new QPushButton("Calculate", this);
    layout->addWidget(compute_button, 0, 0, 1, 3);
    QLabel* ans = new QLabel("ANSWER", this);
    x = new QLabel("X: ", this);
    y = new QLabel("Y: ", this);
    z = new QLabel("Z: ", this);
    layout->addWidget(ans, 7, 1, 1, 2);
    layout->addWidget(x, 8, 0, 1, 2);
    layout->addWidget(y, 9, 0, 1, 2);
    layout->addWidget(z, 10, 0, 1, 2);
    connect(compute_button, &QPushButton::clicked, this, &MainWindow::Calculate);
    setWindowTitle("Forward kinematics");
    setLayout(layout);
    resize(300, 400);
}

void MainWindow::Calculate() {
    std::array<double, 6> theta;
    for(int i = 0; i < 6; ++i) {
        theta[i] = spins[i]->value();
    }
    auto pos = CalculateForwardKinematics(theta);
    x->setText(QString("X: %1 m").arg(pos[0], 0, 'f', 2));
    y->setText(QString("Y: %1 m").arg(pos[1], 0, 'f', 2));
    z->setText(QString("Z: %1 m").arg(pos[2], 0, 'f', 2));
}
