/* Default parameters of the Dyad component OuterController. */
#include "actuator_controller.h"

Config actuator_controller_config(void) {
    Config config = {
        .J_total = 0.00021,
        .Ls = 0.0005,
        .Rs = 0.2,
        .field_weakening = false,
        .i_max = 35.0,
        .k_screw = 6283.185307179586,
        .m_max = 0.95,
        .p = 4.0,
        .psi_m = 0.052,
        .speed_pi_Ni = 0.9,
        .speed_pi_initialization_x0 = 0.0,
        .speed_pi_wp = 1.0,
        .v_max = 0.11,
        .w_pos = 31.41592653589793,
        .w_speed = 251.32741228718345,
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
}

size_t actuator_controller_config_size(void) { return sizeof(Config); }
