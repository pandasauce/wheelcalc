#ifndef WHEELCALC_SRC_GUI_CALCULATORWINDOW_H_
#define WHEELCALC_SRC_GUI_CALCULATORWINDOW_H_

#include "ui_CalculatorWindow.h"

#include <QMainWindow>

namespace WheelCalculator::Gui {

    class CalculatorWindow : public QMainWindow, public Ui::CalculatorWindow {
        Q_OBJECT

    public:
        explicit CalculatorWindow(QWidget *parent = nullptr, Qt::WindowFlags flags = {});

    private slots:
        void click_up();
        void click_down();
    };

}// namespace WheelCalculator::Gui

#endif
