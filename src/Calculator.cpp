#include "Calculator.h"

#include <stdexcept>

namespace WheelCalculator {
    top_parameters_t Calculator::calculate_up_arch(bottom_parameters_t &bottom_parameters) {
        top_parameters_t top_parameters;

        bottom_parameters.overall_diameter_m = bottom_parameters.phys.overall_radius_m * 2;
        bottom_parameters.rim_diameter_m = bottom_parameters.phys.rim_radius_m * 2;
        top_parameters.tyre_tread_width_mm = bottom_parameters.phys.tyre_tread_width_m * 1000;
        bottom_parameters.double_sidewall_mm = 1000 * (bottom_parameters.overall_diameter_m - bottom_parameters.rim_diameter_m);
        bottom_parameters.single_sidewall_mm = bottom_parameters.double_sidewall_mm / 2;

        for (auto &rim : ARCH_RIM_SIZES) {
            if (rim.second == bottom_parameters.phys.rim_radius_m) {
                top_parameters.rim_diameter_inches = rim.first;
                break;
            }
        }
        if (top_parameters.rim_diameter_inches == SHITVAL) {
            throw std::runtime_error{"No Arch rim corresponds to this RIM_RADIUS"};
        }
        double arch_height = bottom_parameters.overall_diameter_m;
        top_parameters.tyre_profile = (((arch_height - (top_parameters.rim_diameter_inches * 0.0254)) / 2) / (top_parameters.tyre_tread_width_mm * 0.001)) / 0.01;

        return top_parameters;
    }

    top_parameters_t Calculator::calculate_up(bottom_parameters_t &bottom_parameters) {
        top_parameters_t top_parameters;

       bottom_parameters.overall_diameter_m = bottom_parameters.phys.overall_radius_m * 2;
       bottom_parameters.rim_diameter_m = bottom_parameters.phys.rim_radius_m * 2;
        top_parameters.tyre_tread_width_mm = bottom_parameters.phys.tyre_tread_width_m * 1000;
        bottom_parameters.double_sidewall_mm = 1000 * (bottom_parameters.overall_diameter_m - bottom_parameters.rim_diameter_m);
        bottom_parameters.single_sidewall_mm = bottom_parameters.double_sidewall_mm / 2;
        top_parameters.tyre_profile = 100 * (bottom_parameters.single_sidewall_mm / top_parameters.tyre_tread_width_mm);
        top_parameters.rim_diameter_inches = (1000 * bottom_parameters.rim_diameter_m) / 25.4;

        return top_parameters;
    }

    bottom_parameters_t Calculator::calculate_down_arch(const top_parameters_t &top_parameters) {
        bottom_parameters_t bottom_parameters;

        // b3 = profile in %
        // b2 = width in mm
        // b4 = rim size in inches
        const double arch_height = (((0.01 * top_parameters.tyre_profile) * top_parameters.tyre_tread_width_mm) * 0.001) * 2 + (top_parameters.rim_diameter_inches * 0.0254);
        const double arch_width_m = top_parameters.tyre_tread_width_mm / 1000;
        const double arch_radius_m = arch_height / 2;
        const double arch_rim_radius_m = ARCH_RIM_SIZES.at(top_parameters.rim_diameter_inches);

        // tyres.ini: WIDTH
        bottom_parameters.phys.tyre_tread_width_m = arch_width_m;
        // this goes to the INNER rim aka "barrel"
        bottom_parameters.single_sidewall_mm = top_parameters.tyre_tread_width_mm * (top_parameters.tyre_profile / 100);
        bottom_parameters.double_sidewall_mm = bottom_parameters.single_sidewall_mm * 2;
        // INNER rim aka "barrel", tyres.ini: RIM_RADIUS
        bottom_parameters.rim_diameter_m = arch_rim_radius_m * 2;
        bottom_parameters.phys.rim_radius_m = arch_rim_radius_m;
        bottom_parameters.overall_diameter_m = arch_radius_m * 2;
        // tyres.ini: RADIUS
        bottom_parameters.phys.overall_radius_m = arch_radius_m;

        return bottom_parameters;
    }

    bottom_parameters_t Calculator::calculate_down(const top_parameters_t &top_parameters) {
        bottom_parameters_t bottom_parameters;

        // tyres.ini: WIDTH
        bottom_parameters.phys.tyre_tread_width_m = top_parameters.tyre_tread_width_mm / 1000;
        // this goes to the INNER rim aka "barrel"
        bottom_parameters.single_sidewall_mm = top_parameters.tyre_tread_width_mm * (top_parameters.tyre_profile / 100);
        bottom_parameters.double_sidewall_mm = bottom_parameters.single_sidewall_mm * 2;
        // INNER rim aka "barrel", tyres.ini: RIM_RADIUS
        const double rim_diameter_mm = top_parameters.rim_diameter_inches * 25.4;
        bottom_parameters.rim_diameter_m = rim_diameter_mm / 1000;
        const double rim_radius_mm = rim_diameter_mm / 2;
        bottom_parameters.phys.rim_radius_m = rim_radius_mm / 1000;
        const double overall_diameter_mm = rim_diameter_mm + bottom_parameters.double_sidewall_mm;
        bottom_parameters.overall_diameter_m = overall_diameter_mm / 1000;
        // tyres.ini: RADIUS
        const double overall_radius_mm = overall_diameter_mm / 2;
        bottom_parameters.phys.overall_radius_m = overall_radius_mm / 1000;

        return bottom_parameters;
    }
}// namespace WheelCalculator