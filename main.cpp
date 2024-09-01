#include "src/Gui/CalculatorWindow.h"
#include <QApplication>
#include <QPushButton>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    WheelCalculator::Gui::CalculatorWindow mainWin;
    mainWin.show();
    return QApplication::exec();
}
