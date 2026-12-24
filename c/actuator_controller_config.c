/* Default parameters of the Dyad component OuterController. */
#include "actuator_controller.h"

Config actuator_controller_config(void) {
    Config config = {
        .J_total = 0.000208,
        .Ls = 0.0005,
        .Rs = 0.2,
        .field_weakening = false,
        .i_max = 36.0,
        .k_screw = 6283.185307179586,
        .p = 4.0,
        .psi_m = 0.052,
        .speed_pi_Ni = 0.9,
        .speed_pi_initialization_x0 = 0.0,
        .speed_pi_wp = 1.0,
        .v_max = 0.11,
        .w_pos = 31.41592653589793,
        .w_speed = 251.32741228718345,
        .weakening_k_v = 0.98,
        .weakening_m_max = 0.95,
    };
    return config;
}

/* Defaults with the two values that the actuator model sets. */
void actuator_controller_configure(Config *config, bool field_weakening, double i_max) {
    *config = actuator_controller_config();
    config->field_weakening = field_weakening;
    config->i_max = i_max;
}

size_t actuator_controller_config_size(void) { return sizeof(Config); }
