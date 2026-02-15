#ifndef CALCULATOR_H
#define CALCULATOR_H

#define SHITVAL -1.0
#include <map>
#include <stdexcept>

namespace WheelCalculator {

    inline const std::map<double, double> ARCH_RIM_SIZES = {
        {13.0, 0.1822},
        {14.0, 0.1949},
        {15.0, 0.2076},
        {16.0, 0.2201},
        {17.0, 0.2358},
        {18.0, 0.2485},
        {19.0, 0.2612},
        {20.0, 0.2739},
        {21.0, 0.2866},
        {22.0, 0.2993},
        {23.0, 0.3120},
        {24.0, 0.3247}
    };

    class rim_error final : public std::runtime_error {
    public:
      explicit rim_error(const std::string& what = "") : std::runtime_error(what) {}
    };

    struct phys_parameters_t {
        double rim_radius_m;
        double overall_radius_m;
        double tyre_tread_width_m;
    };

    struct top_parameters_t {
        double tyre_tread_width_mm = SHITVAL;
        double tyre_profile = SHITVAL;
        double rim_diameter_inches = SHITVAL;
    };

    struct bottom_parameters_t {
        phys_parameters_t phys = {SHITVAL, SHITVAL, SHITVAL};
        double single_sidewall_mm = SHITVAL;
        double double_sidewall_mm = SHITVAL;
        double overall_diameter_m = SHITVAL;
        double rim_diameter_m = SHITVAL;
    };

    class Calculator {
    public:
        static top_parameters_t calculate_up_arch(bottom_parameters_t &bottom_parameters);
        static top_parameters_t calculate_up(bottom_parameters_t &bottom_parameters);
        static bottom_parameters_t calculate_down_arch(const top_parameters_t &top_parameters);
        static bottom_parameters_t calculate_down(const top_parameters_t &top_parameters);
    };

}// namespace WheelCalculator

#endif//CALCULATOR_H
