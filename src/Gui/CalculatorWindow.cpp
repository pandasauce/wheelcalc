#include "CalculatorWindow.h"

#include "../Calculator.h"

#include <QMessageBox>

namespace WheelCalculator::Gui {
    CalculatorWindow::CalculatorWindow(QWidget *parent, Qt::WindowFlags flags) : QMainWindow(parent, flags), Ui::CalculatorWindow() {
        this->setupUi(this);
        connect(this->btnUp, SIGNAL(clicked()), this, SLOT(click_up()));
        connect(this->btnDown, SIGNAL(clicked()), this, SLOT(click_down()));
    }

    void CalculatorWindow::click_up() {
        bool rim_radius_ok = true;
        bool overall_radius_ok = true;
        bool tyre_tread_width_ok = true;

        const double rim_radius_m = this->leRimRadiusM->text().toDouble(&rim_radius_ok);
        const double overall_radius_m = this->leOverallRadiusM->text().toDouble(&overall_radius_ok);
        const double tyre_tread_width_m = this->leTyreWidthM->text().toDouble(&tyre_tread_width_ok);

        if (!rim_radius_ok || !overall_radius_ok || !tyre_tread_width_ok) {
            QMessageBox::warning(this, "Error", "Your inputs suck, not proceeding");
            return;
        }

        const bool arch_mode = this->cbArchMode->isChecked();

        bottom_parameters_t bottom;
        bottom.phys.rim_radius_m = rim_radius_m;
        bottom.phys.overall_radius_m = overall_radius_m;
        bottom.phys.tyre_tread_width_m = tyre_tread_width_m;

        top_parameters_t top;
        if (arch_mode) {
            try {
                top = Calculator::calculate_up_arch(bottom);
            } catch (rim_error &err) {
                QMessageBox::critical(this, "Error", "Could not determine the rim size, probably not one from Arch");
                return;
            }
        } else {
            top = Calculator::calculate_up(bottom);
        }

        this->leTyreWidth->setText(QString::number(top.tyre_tread_width_mm));
        this->leTyreProfile->setText(QString::number(top.tyre_profile));
        this->leTyreRim->setText(QString::number(top.rim_diameter_inches));

        this->leSingleSidewallHeight->setText(QString::number(bottom.single_sidewall_mm));
        this->leDoubleSidewallHeight->setText(QString::number(bottom.double_sidewall_mm));
        this->leOverallDiameterM->setText(QString::number(bottom.overall_diameter_m));
        this->leRimDiameterM->setText(QString::number(bottom.rim_diameter_m));
    }

    void CalculatorWindow::click_down() {
        bool tyre_tread_width_ok = true;
        bool tyre_profile_ok = true;
        bool tyre_rim_diameter_ok = true;

        // also known as "section width", same as tyres.ini: WIDTH
        const double tyre_tread_width = this->leTyreWidth->text().toDouble(&tyre_tread_width_ok);
        const double tyre_profile = this->leTyreProfile->text().toDouble(&tyre_profile_ok);
        const double tyre_rim_diameter = this->leTyreRim->text().toDouble(&tyre_rim_diameter_ok);

        if (!tyre_tread_width_ok || !tyre_profile_ok || !tyre_rim_diameter_ok) {
            QMessageBox::warning(this, "Error", "Your inputs suck, not proceeding");
            return;
        }

        const bool arch_mode = this->cbArchMode->isChecked();

        const top_parameters_t top = {tyre_tread_width, tyre_profile, tyre_rim_diameter};
        bottom_parameters_t bottom;
        if (arch_mode) {
            bottom = Calculator::calculate_down_arch(top);
        } else {
            bottom = Calculator::calculate_down(top);
        }

        this->leTyreWidthM->setText(QString::number(bottom.phys.tyre_tread_width_m));
        this->leSingleSidewallHeight->setText(QString::number(bottom.single_sidewall_mm));
        this->leDoubleSidewallHeight->setText(QString::number(bottom.double_sidewall_mm));
        this->leOverallDiameterM->setText(QString::number(bottom.overall_diameter_m));
        this->leOverallRadiusM->setText(QString::number(bottom.phys.overall_radius_m));
        this->leRimDiameterM->setText(QString::number(bottom.rim_diameter_m));
        this->leRimRadiusM->setText(QString::number(bottom.phys.rim_radius_m));
    }
}// namespace WheelCalculator::Gui
