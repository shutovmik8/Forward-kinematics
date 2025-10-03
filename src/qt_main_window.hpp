#pragma once

#include <QWidget>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QPushButton>
#include <array>

class MainWindow : public QWidget {
public:
    MainWindow(QWidget *parent = nullptr);
    void Calculate();

private:
    QDoubleSpinBox* spins[6];
    QLabel* x;
    QLabel* y;
    QLabel* z;
    QPushButton* compute_button;
};
