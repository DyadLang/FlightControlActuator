/* Default parameters of the Dyad component OuterController. */
#include "actuator_controller.h"

Config actuator_controller_config(void) {
    Config config = {
        .J_total = 2.774e-5,
        .Ls = 0.000225,
        .Rs = 0.25,
        .field_weakening = false,
        .i_max = 22.29,
        .k_screw = 30872.0,
        .m_max = 0.95,
        .p = 5.0,
        .psi_m = 0.0149,
        .speed_pi_Ni = 0.9,
        .speed_pi_initialization_x0 = 0.0,
        .speed_pi_wp = 1.0,
        .v_max = 0.05766,
        .voltage_filter_V0 = 270.0,
        .w_falL = 1.0e6,
        .w_pos = 40.6,
        .w_rise = 1000.0,
        .w_speed = 628.3185307179587,
        .weakening_k_v = 0.98,
    };
    return config;
}

/* Sets every value that the actuator model passes. The order is that of
 * CONTROLLER_SETTINGS in dyad/Components/generated_controller.jl. */
void actuator_controller_configure(Config *config, const double *settings) {
    *config = actuator_controller_config();
    config->field_weakening = settings[0] > 0.5;
    config->w_pos = settings[1];
    config->w_speed = settings[2];
    config->v_max = settings[3];
    config->i_max = settings[4];
    config->k_screw = settings[5];
    config->J_total = settings[6];
    config->p = settings[7];
    config->Rs = settings[8];
    config->Ls = settings[9];
    config->psi_m = settings[10];
    config->m_max = settings[11];
    config->w_rise = settings[12];
    config->w_falL = settings[13];
}

size_t actuator_controller_config_size(void) { return sizeof(Config); }
