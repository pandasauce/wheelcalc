#include "CalculatorWindow.h"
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

        // RIM_RADIUS = rim_radius_mm
        // RADIUS = overall_radius_mm
        // WIDTH = tyre_tread_width_m
        double rim_radius_m = this->leRimRadiusM->text().toDouble(&rim_radius_ok);
        double overall_radius_m = this->leOverallRadiusM->text().toDouble(&overall_radius_ok);
        double tyre_tread_width_m = this->leTyreWidthM->text().toDouble(&tyre_tread_width_ok);

        if (!rim_radius_ok || !overall_radius_ok || !tyre_tread_width_ok) {
            QMessageBox::warning(this, "Error", "Your inputs suck, not proceeding");
            return;
        }

        double overall_diameter_m = overall_radius_m * 2;
        double rim_diameter_m = rim_radius_m * 2;
        double tyre_tread_width_mm = tyre_tread_width_m * 1000;
        double double_sidewall_mm = 1000 * (overall_diameter_m - rim_diameter_m);
        double single_sidewall_mm = double_sidewall_mm / 2;
        double tyre_profile = 100 * (single_sidewall_mm / tyre_tread_width_mm);
        double rim_diameter_inches = (1000 * rim_diameter_m) / 25.4;

        this->leTyreWidth->setText(QString::number(tyre_tread_width_mm));
        this->leTyreProfile->setText(QString::number(tyre_profile));
        this->leTyreRim->setText(QString::number(rim_diameter_inches));

        this->leSingleSidewallHeight->setText(QString::number(single_sidewall_mm));
        this->leDoubleSidewallHeight->setText(QString::number(double_sidewall_mm));
        this->leOverallDiameterM->setText(QString::number(overall_diameter_m));
        this->leRimDiameterM->setText(QString::number(rim_diameter_m));
    }

    void CalculatorWindow::click_down() {
        bool tyre_tread_width_ok = true;
        bool tyre_profile_ok = true;
        bool tyre_rim_diameter_ok = true;

        // also known as "section width", same as tyres.ini: WIDTH
        double tyre_tread_width = this->leTyreWidth->text().toDouble(&tyre_tread_width_ok);
        double tyre_profile = this->leTyreProfile->text().toDouble(&tyre_profile_ok);
        double tyre_rim_diameter = this->leTyreRim->text().toDouble(&tyre_rim_diameter_ok);

        if (!tyre_tread_width_ok || !tyre_profile_ok || !tyre_rim_diameter_ok) {
            QMessageBox::warning(this, "Error", "Your inputs suck, not proceeding");
            return;
        }

        // tyres.ini: WIDTH
        double tyre_tread_width_m = tyre_tread_width / 1000;
        // this goes to the INNER rim aka "barrel"
        double single_sidewall = tyre_tread_width * (tyre_profile/100);
        double double_sidewall = single_sidewall * 2;
        // INNER rim aka "barrel", tyres.ini: RIM_RADIUS
        double rim_diameter_mm = tyre_rim_diameter * 25.4;
        double rim_radius_mm = rim_diameter_mm / 2;
        double overall_diameter_mm = rim_diameter_mm + double_sidewall;
        // tyres.ini: RADIUS
        double overall_radius_mm = overall_diameter_mm / 2;

        this->leTyreWidthM->setText(QString::number(tyre_tread_width_m));
        this->leSingleSidewallHeight->setText(QString::number(single_sidewall));
        this->leDoubleSidewallHeight->setText(QString::number(double_sidewall));
        this->leOverallDiameterM->setText(QString::number(overall_diameter_mm/1000));
        this->leOverallRadiusM->setText(QString::number(overall_radius_mm/1000));
        this->leRimDiameterM->setText(QString::number(rim_diameter_mm/1000));
        this->leRimRadiusM->setText(QString::number(rim_radius_mm/1000));
    }
}// namespace WheelCalculator::Gui
