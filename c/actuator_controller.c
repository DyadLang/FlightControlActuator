#include "actuator_controller.h"


static double caret_f64_i64_f1365eec(double x, int64_t n);
static double pow_body_f64_i64_f1365eec(double x, int64_t n);
static double sqrt_f64(double x);
static double clamp_f64_f64_f64(double x, double lo, double hi);

/* function ^(x::Float64, n::Int64) at special/pow.jl:58 */
static double caret_f64_i64_f1365eec(double x, int64_t n) {
double ssa_3;
(void)n;
/* SSA %1 in ^ */

/* SSA %2 in ^ */

/* SSA %3 in ^ */
ssa_3 = pow_body_f64_i64_f1365eec(x, 2LL);

/* SSA %4 in ^ */
// cppcheck-suppress misra-c2012-15.5 ; structured Julia control flow
return ssa_3;
}

/* function pow_body(x::Float64, n::Int64) at special/pow.jl:118 */
static double pow_body_f64_i64_f1365eec(double x, int64_t n) {
double arg_1;
double arg_2;
double arg_3;
double arg_4;
int64_t arg_5;
double arg_6;
double arg_7;
double arg_8;
double arg_9;
int64_t arg_10;
bool ssa_8;
bool while_cond;
int64_t ssa_10;
bool ssa_11;
NTuple2_f64 ssa_47;
double ssa_13;
double ssa_14;
double ssa_15;
double ssa_16;
double ssa_17;
double ssa_18;
double ssa_19;
double ssa_20;
double ssa_21;
double ssa_22;
double ssa_23;
double ssa_24;
double ssa_25;
double ssa_26;
int64_t ssa_27;
Tuple_f64_f64_f64_f64_i64 ssa_49;
double ssa_3;
double ssa_4;
double ssa_5;
double ssa_6;
int64_t ssa_7;
double ssa_29;
double ssa_30;
double ssa_31;
bool ssa_32;
bool ssa_33;
bool ssa_34;
double ssa_35;
bool ssa_36;
bool ssa_37;
bool ssa_38;
bool ssa_39;
bool ssa_40;
bool ssa_41;
bool ssa_42;
double ssa_43;
double ssa_44;
double ssa_45;
(void)n;
/* SSA %1 in pow_body */

/* SSA %2 in pow_body */

/* SSA %49 in pow_body */
arg_1 = 0.0;
arg_2 = -0.0;
arg_3 = 1.0;
arg_4 = x;
arg_5 = 2LL;
while (1) {

/* SSA %8 in pow_body */
ssa_8 = ((1LL) < (arg_5));

/* SSA %49 in pow_body */
while_cond = ssa_8;
arg_6 = arg_1;
arg_7 = arg_2;
arg_8 = arg_3;
arg_9 = arg_4;
arg_10 = arg_5;
if (!while_cond) { break; }

/* SSA %10 in pow_body */
ssa_10 = ((arg_10) & (1LL));

/* SSA %11 in pow_body */
ssa_11 = ((0LL) < (ssa_10));

/* SSA %47 in pow_body */
if (ssa_11) {

/* SSA %13 in pow_body */
ssa_13 = ((arg_9) * (arg_6));

/* SSA %14 in pow_body */
ssa_14 = fma(arg_8, arg_7, ssa_13);

/* SSA %15 in pow_body */
ssa_15 = ((arg_9) * (arg_8));

/* SSA %16 in pow_body */
ssa_16 = (-(ssa_15));

/* SSA %17 in pow_body */
ssa_17 = fma(arg_9, arg_8, ssa_16);

/* SSA %18 in pow_body */
ssa_18 = ((ssa_17) + (ssa_14));

/* SSA %47 in pow_body */
ssa_47 = (NTuple2_f64){ .elements = { ssa_18, ssa_15 } };
} else {
ssa_47 = (NTuple2_f64){ .elements = { arg_6, arg_8 } };
}

/* SSA %19 in pow_body */
ssa_19 = ssa_47.elements[0];

/* SSA %20 in pow_body */
ssa_20 = ssa_47.elements[1];

/* SSA %21 in pow_body */
ssa_21 = ((arg_9) * (2.0));

/* SSA %22 in pow_body */
ssa_22 = ((ssa_21) * (arg_7));

/* SSA %23 in pow_body */
ssa_23 = ((arg_9) * (arg_9));

/* SSA %24 in pow_body */
ssa_24 = (-(ssa_23));

/* SSA %25 in pow_body */
ssa_25 = fma(arg_9, arg_9, ssa_24);

/* SSA %26 in pow_body */
ssa_26 = ((ssa_25) + (ssa_22));

/* SSA %27 in pow_body */
uint64_t bitcast_src1;
bitcast_src1 = ((((uint64_t)(arg_10))) >> (1ULL));
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&ssa_27, &bitcast_src1, sizeof(ssa_27));

/* SSA %49 in pow_body */
arg_1 = ssa_19;
arg_2 = ssa_26;
arg_3 = ssa_20;
arg_4 = ssa_23;
arg_5 = ssa_27;
}
ssa_49 = (Tuple_f64_f64_f64_f64_i64){ .f1 = arg_1, .f2 = arg_2, .f3 = arg_3, .f4 = arg_4, .f5 = arg_5 };

/* SSA %3 in pow_body */
ssa_3 = ssa_49.f1;

/* SSA %4 in pow_body */
ssa_4 = ssa_49.f2;

/* SSA %5 in pow_body */
ssa_5 = ssa_49.f3;

/* SSA %6 in pow_body */
ssa_6 = ssa_49.f4;

/* SSA %7 in pow_body */
ssa_7 = ssa_49.f5;

/* SSA %29 in pow_body */
ssa_29 = ((ssa_6) * (ssa_3));

/* SSA %30 in pow_body */
ssa_30 = fma(ssa_5, ssa_4, ssa_29);

/* SSA %31 in pow_body */
ssa_31 = ((ssa_6) - (ssa_6));

/* SSA %32 in pow_body */
ssa_32 = ((ssa_31) == (ssa_31));

/* SSA %33 in pow_body */
ssa_33 = (!(ssa_32));

/* SSA %34 in pow_body */
ssa_34 = (!(ssa_33));

/* SSA %35 in pow_body */
ssa_35 = ((ssa_30) - (ssa_30));

/* SSA %36 in pow_body */
ssa_36 = ((ssa_35) == (ssa_35));

/* SSA %37 in pow_body */
ssa_37 = (!(ssa_36));

/* SSA %38 in pow_body */
ssa_38 = (!(ssa_37));

/* SSA %39 in pow_body */
ssa_39 = ((ssa_34) & (ssa_38));

/* SSA %40 in pow_body */
ssa_40 = ((ssa_30) == (0.0));

/* SSA %41 in pow_body */
ssa_41 = (!(ssa_40));

/* SSA %42 in pow_body */
ssa_42 = ((ssa_39) & (ssa_41));

/* SSA %43 in pow_body */
ssa_43 = fma(ssa_6, ssa_5, ssa_30);

/* SSA %44 in pow_body */
ssa_44 = ((ssa_6) * (ssa_5));

/* SSA %45 in pow_body */
ssa_45 = ((ssa_42) ? (ssa_43) : (ssa_44));

/* SSA %46 in pow_body */
// cppcheck-suppress misra-c2012-15.5 ; structured Julia control flow
return ssa_45;
}

/* function sqrt(x::Float64) at math.jl:644 */
static double sqrt_f64(double x) {
bool ssa_1;
double ssa_5;
/* SSA %1 in sqrt */
ssa_1 = ((x) < (0.0));

/* SSA %7 in sqrt */
if (ssa_1) {

/* SSA %3 in sqrt */
synch_fatal("DomainError in throw_complex_domainerror");

/* SSA %4 in sqrt */
synch_fatal("entered unreachable code");
} else {

/* SSA %5 in sqrt */
ssa_5 = sqrt(x);

/* SSA %6 in sqrt */
// cppcheck-suppress misra-c2012-15.5 ; structured Julia control flow
return ssa_5;
}
}

/* function clamp(x::Float64, lo::Float64, hi::Float64) at intfuncs.jl:1403 */
static double clamp_f64_f64_f64(double x, double lo, double hi) {
bool ssa_1;
bool ssa_4;
/* SSA %1 in clamp */
ssa_1 = ((hi) < (x));

/* SSA %9 in clamp */
if (ssa_1) {

/* SSA %3 in clamp */
// cppcheck-suppress misra-c2012-15.5 ; structured Julia control flow
return hi;
} else {

/* SSA %4 in clamp */
ssa_4 = ((x) < (lo));

/* SSA %8 in clamp */
if (ssa_4) {

/* SSA %6 in clamp */
// cppcheck-suppress misra-c2012-15.5 ; structured Julia control flow
return lo;
} else {

/* SSA %7 in clamp */
// cppcheck-suppress misra-c2012-15.5 ; structured Julia control flow
return x;
}
}
}

/* @node top(x_ref::Float64, v_ref::Float64, x::Float64, w::Float64, v_dc::Float64, clock1::Bool, config::SynchToolkit.SynchRuntime.Config) at SynchToolkit/FUnNU/src/runtime_compiled.jl:76 */
// cppcheck-suppress-begin misra-c2012-8.7 ; exported entry point
actuator_controller_out actuator_controller_step(double x_ref, double v_ref, double x, double w, double v_dc, bool clock1, Config * config, actuator_controller_mem* self) {
double speed_pi_I_u28_t_u29_3;
bool first_tick_5;
double speed_pi_eI_u28_t_u29_4;
bool first_tick_6;
double position_loop_v_ref_u28_t_u29;
double position_loop_x_u28_t_u29;
double position_loop_x_ref_u28_t_u29;
double position_loop_w_ref_u28_t_u29;
double speed_pi_u_s_u28_t_u29;
double speed_pi_u_m_u28_t_u29;
double speed_pi_e_u28_t_u29;
double speed_pi_uff_u28_t_u29;
double weakening_v_dc_u28_t_u29;
double weakening_w_u28_t_u29;
double weakening_v_plan_u28_t_u29;
double weakening_w_e_u28_t_u29;
double weakening_ca_u28_t_u29;
double weakening_cb_u28_t_u29;
double weakening_c_max_u28_t_u29;
double weakening_qa_u28_t_u29;
double weakening_qb_u28_t_u29;
double weakening_cc_u28_t_u29;
double anon_1;
double speed_pi_I_u28_t_u29_SYNshiftn1;
int64_t anon_2;
double speed_pi_eI_u28_t_u29_SYNshiftn1;
double speed_pi_I_u28_t_u29;
double speed_pi_v_u28_t_u29;
double speed_pi_y_u28_t_u29;
double speed_pi_ut_u28_t_u29;
double speed_pi_eI_u28_t_u29;
double weakening_i_q_in_u28_t_u29;
double weakening_i_q_lim_u28_t_u29;
double weakening_i_d_circle_u28_t_u29;
double weakening_qc_u28_t_u29;
double weakening_disc_u28_t_u29;
double weakening_i_d_fw_u28_t_u29;
double weakening_i_d_ref_u28_t_u29;
double weakening_i_q_ref_u28_t_u29;
double i_d_ref = 0.0;
double i_q_ref = 0.0;
/* equation speed_pi₊I(t)@3 = pre(speed_pi₊I(t)) */
speed_pi_I_u28_t_u29_3 = self->speed_pi_I_u28_t_u29;

/* equation first_tick@5 = pre(false; init=true) */
first_tick_5 = self->first_tick_5;

/* equation speed_pi₊eI(t)@4 = pre(speed_pi₊eI(t)) */
speed_pi_eI_u28_t_u29_4 = self->speed_pi_eI_u28_t_u29;

/* equation first_tick@6 = pre(false; init=true) */
first_tick_6 = self->first_tick_6;

/* equation position_loop₊v_ref(t) = v_ref */
if (clock1) {
position_loop_v_ref_u28_t_u29 = v_ref;

/* equation position_loop₊x(t) = x */
position_loop_x_u28_t_u29 = x;

/* equation position_loop₊x_ref(t) = x_ref */
position_loop_x_ref_u28_t_u29 = x_ref;

/* equation position_loop₊w_ref(t) = *(min(max(+(*(+(*(-1, position_loop₊x(t)), position_loop₊x_ref(t)), getfield(when(config, clock1), :w_pos)), position_loop₊v_ref(t)), *(-1, getfield(when(config, clock1), :v_max))), getfield(when(config, clock1), :v_max)), getfield(when(config, clock1), :k_screw)) */
double bitcast_src1;
bitcast_src1 = ((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29));
uint64_t bitcast2;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast2, &bitcast_src1, sizeof(bitcast2));
double bitcast_src3;
bitcast_src3 = ((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29));
uint64_t bitcast4;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast4, &bitcast_src3, sizeof(bitcast4));
double bitcast_src5;
bitcast_src5 = ((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29));
uint64_t bitcast6;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast6, &bitcast_src5, sizeof(bitcast6));
double bitcast_src7;
bitcast_src7 = ((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29));
uint64_t bitcast8;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast8, &bitcast_src7, sizeof(bitcast8));
double bitcast_src9;
bitcast_src9 = ((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29));
uint64_t bitcast10;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast10, &bitcast_src9, sizeof(bitcast10));
double bitcast_src11;
bitcast_src11 = ((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29));
uint64_t bitcast12;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast12, &bitcast_src11, sizeof(bitcast12));
double bitcast_src13;
double bitcast_src14;
bitcast_src14 = ((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29));
uint64_t bitcast15;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast15, &bitcast_src14, sizeof(bitcast15));
bitcast_src13 = ((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) != (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((bitcast15) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))))))))));
uint64_t bitcast16;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast16, &bitcast_src13, sizeof(bitcast16));
double bitcast_src17;
bitcast_src17 = ((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29));
uint64_t bitcast18;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast18, &bitcast_src17, sizeof(bitcast18));
position_loop_w_ref_u28_t_u29 = ((((((((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) != (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((bitcast2) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))))))))))) != (((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) != (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((bitcast4) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))))))))))))) ? (((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) != (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((bitcast6) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))))))))))) : (((((config->v_max) != (config->v_max))) ? (config->v_max) : (((((((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) != (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((bitcast8) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))))))))))) < (config->v_max))) ? (((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) != (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((bitcast10) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))))))))))) : (((((config->v_max) < (((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) != (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((bitcast12) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))))))))))))) ? (config->v_max) : (((((((bitcast16) & (9223372036854775808ULL))) != (0ULL))) ? (((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) != (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))) ? (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))) : (((((((bitcast18) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) + (position_loop_v_ref_u28_t_u29))))))))))))) : (config->v_max))))))))))) * (config->k_screw));

/* equation speed_pi₊u_s(t) = position_loop₊w_ref(t) */
speed_pi_u_s_u28_t_u29 = position_loop_w_ref_u28_t_u29;

/* equation speed_pi₊u_m(t) = w */
speed_pi_u_m_u28_t_u29 = w;

/* equation speed_pi₊e(t) = +(speed_pi₊u_s(t), *(-1, speed_pi₊u_m(t))) */
speed_pi_e_u28_t_u29 = ((speed_pi_u_s_u28_t_u29) + (((-1.0) * (speed_pi_u_m_u28_t_u29))));

/* equation speed_pi₊uff(t) = 0.0 */
speed_pi_uff_u28_t_u29 = 0.0;

/* equation weakening₊v_dc(t) = v_dc */
weakening_v_dc_u28_t_u29 = v_dc;

/* equation weakening₊w(t) = w */
weakening_w_u28_t_u29 = w;

/* equation weakening₊v_plan(t) = *(0.5773502691896258, weakening₊v_dc(t), getfield(when(config, clock1), :weakening₊m_max), getfield(when(config, clock1), :weakening₊k_v)) */
weakening_v_plan_u28_t_u29 = ((((((0.5773502691896258) * (weakening_v_dc_u28_t_u29))) * (config->weakening_m_max))) * (config->weakening_k_v));

/* equation weakening₊w_e(t) = *(weakening₊w(t), getfield(when(config, clock1), :p)) */
weakening_w_e_u28_t_u29 = ((weakening_w_u28_t_u29) * (config->p));

/* equation weakening₊ca(t) = *(getfield(when(config, clock1), :Ls), getfield(when(config, clock1), :psi_m), ^(weakening₊w_e(t), 2)) */
weakening_ca_u28_t_u29 = ((((config->Ls) * (config->psi_m))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)));

/* equation weakening₊cb(t) = *(getfield(when(config, clock1), :Rs), getfield(when(config, clock1), :psi_m), weakening₊w_e(t)) */
weakening_cb_u28_t_u29 = ((((config->Rs) * (config->psi_m))) * (weakening_w_e_u28_t_u29));

/* equation weakening₊c_max(t) = *(sqrt(+(1.0e-12, ^(weakening₊ca(t), 2), ^(weakening₊cb(t), 2))), getfield(when(config, clock1), :i_max)) */
weakening_c_max_u28_t_u29 = ((sqrt_f64(((((1.0e-12) + (caret_f64_i64_f1365eec(weakening_ca_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_cb_u28_t_u29, 2LL))))) * (config->i_max));

/* equation weakening₊qa(t) = +(*(^(getfield(when(config, clock1), :Ls), 2), ^(weakening₊w_e(t), 2)), ^(getfield(when(config, clock1), :Rs), 2)) */
weakening_qa_u28_t_u29 = ((((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->Rs, 2LL)));

/* equation weakening₊qb(t) = *(getfield(when(config, clock1), :Ls), getfield(when(config, clock1), :psi_m), ^(weakening₊w_e(t), 2)) */
weakening_qb_u28_t_u29 = ((((config->Ls) * (config->psi_m))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)));

/* equation weakening₊cc(t) = min(max(/(+(^(weakening₊v_plan(t), 2), *(-1, +(^(getfield(when(config, clock1), :psi_m), 2), *(^(getfield(when(config, clock1), :Ls), 2), ^(getfield(when(config, clock1), :i_max), 2))), ^(weakening₊w_e(t), 2)), *(-1, ^(getfield(when(config, clock1), :Rs), 2), ^(getfield(when(config, clock1), :i_max), 2))), 2), *(-1, weakening₊c_max(t))), weakening₊c_max(t)) */
double bitcast_src19;
bitcast_src19 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast20;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast20, &bitcast_src19, sizeof(bitcast20));
double bitcast_src21;
bitcast_src21 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast22;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast22, &bitcast_src21, sizeof(bitcast22));
double bitcast_src23;
bitcast_src23 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast24;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast24, &bitcast_src23, sizeof(bitcast24));
double bitcast_src25;
bitcast_src25 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast26;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast26, &bitcast_src25, sizeof(bitcast26));
double bitcast_src27;
bitcast_src27 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast28;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast28, &bitcast_src27, sizeof(bitcast28));
double bitcast_src29;
bitcast_src29 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast30;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast30, &bitcast_src29, sizeof(bitcast30));
double bitcast_src31;
double bitcast_src32;
bitcast_src32 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast33;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast33, &bitcast_src32, sizeof(bitcast33));
bitcast_src31 = ((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast33) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))));
uint64_t bitcast34;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast34, &bitcast_src31, sizeof(bitcast34));
double bitcast_src35;
bitcast_src35 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast36;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast36, &bitcast_src35, sizeof(bitcast36));
weakening_cc_u28_t_u29 = ((((((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast20) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))))) != (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast22) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))))))) ? (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast24) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))))) : (((((weakening_c_max_u28_t_u29) != (weakening_c_max_u28_t_u29))) ? (weakening_c_max_u28_t_u29) : (((((((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast26) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))))) < (weakening_c_max_u28_t_u29))) ? (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast28) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))))) : (((((weakening_c_max_u28_t_u29) < (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast30) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))))))) ? (weakening_c_max_u28_t_u29) : (((((((bitcast34) & (9223372036854775808ULL))) != (0ULL))) ? (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast36) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))))) : (weakening_c_max_u28_t_u29))))))))));

/* equation anon@1 = getfield(when(config, clock1), :speed_pi₊initialization__x0) */
anon_1 = config->speed_pi_initialization_x0;

/* equation speed_pi₊I(t)SYNshiftn1 = if first_tick@5 then anon@1 else speed_pi₊I(t)@3 */
speed_pi_I_u28_t_u29_SYNshiftn1 = ((first_tick_5) ? (anon_1) : (speed_pi_I_u28_t_u29_3));

/* equation anon@2 = 0 */
anon_2 = 0LL;

/* equation speed_pi₊eI(t)SYNshiftn1 = if first_tick@6 then Float64(anon@2) else speed_pi₊eI(t)@4 */
speed_pi_eI_u28_t_u29_SYNshiftn1 = ((first_tick_6) ? (((double)(anon_2))) : (speed_pi_eI_u28_t_u29_4));

/* equation speed_pi₊I(t) = +(speed_pi₊I(t)SYNshiftn1, *(speed_pi₊eI(t)SYNshiftn1, 0.0005, /(*(1/ /4, getfield(when(config, clock1), :J_total), ^(getfield(when(config, clock1), :w_speed), 2)), *(1.5, getfield(when(config, clock1), :p), getfield(when(config, clock1), :psi_m))))) */
speed_pi_I_u28_t_u29 = ((speed_pi_I_u28_t_u29_SYNshiftn1) + (((((speed_pi_eI_u28_t_u29_SYNshiftn1) * (0.0005))) * (((((((0.25) * (config->J_total))) * (caret_f64_i64_f1365eec(config->w_speed, 2LL)))) / (((((1.5) * (config->p))) * (config->psi_m))))))));

/* equation speed_pi₊v(t) = +(speed_pi₊uff(t), *(/(*(getfield(when(config, clock1), :J_total), getfield(when(config, clock1), :w_speed)), *(1.5, getfield(when(config, clock1), :p), getfield(when(config, clock1), :psi_m))), +(*(speed_pi₊u_s(t), getfield(when(config, clock1), :speed_pi₊wp)), *(-1, speed_pi₊u_m(t)))), speed_pi₊I(t)) */
speed_pi_v_u28_t_u29 = ((((speed_pi_uff_u28_t_u29) + (((((((config->J_total) * (config->w_speed))) / (((((1.5) * (config->p))) * (config->psi_m))))) * (((((speed_pi_u_s_u28_t_u29) * (config->speed_pi_wp))) + (((-1.0) * (speed_pi_u_m_u28_t_u29))))))))) + (speed_pi_I_u28_t_u29));

/* equation speed_pi₊y(t) = clamp(speed_pi₊v(t), if <(0, getfield(when(config, clock1), :i_max)) then *(-1, getfield(when(config, clock1), :i_max)) else -Inf, getfield(when(config, clock1), :i_max)) */
speed_pi_y_u28_t_u29 = clamp_f64_f64_f64(speed_pi_v_u28_t_u29, ((((((0.0) < (config->i_max))) | (false))) ? (((-1.0) * (config->i_max))) : ((-INFINITY))), config->i_max);

/* equation speed_pi₊ut(t) = speed_pi₊y(t) */
speed_pi_ut_u28_t_u29 = speed_pi_y_u28_t_u29;

/* equation speed_pi₊eI(t) = +(/(+(*(-1, speed_pi₊v(t)), speed_pi₊ut(t)), *(/(*(getfield(when(config, clock1), :J_total), getfield(when(config, clock1), :w_speed)), *(1.5, getfield(when(config, clock1), :p), getfield(when(config, clock1), :psi_m))), getfield(when(config, clock1), :speed_pi₊Ni))), speed_pi₊e(t)) */
speed_pi_eI_u28_t_u29 = ((((((((-1.0) * (speed_pi_v_u28_t_u29))) + (speed_pi_ut_u28_t_u29))) / (((((((config->J_total) * (config->w_speed))) / (((((1.5) * (config->p))) * (config->psi_m))))) * (config->speed_pi_Ni))))) + (speed_pi_e_u28_t_u29));

/* equation weakening₊i_q_in(t) = speed_pi₊y(t) */
weakening_i_q_in_u28_t_u29 = speed_pi_y_u28_t_u29;

/* equation weakening₊i_q_lim(t) = min(max(weakening₊i_q_in(t), *(-1, getfield(when(config, clock1), :i_max))), getfield(when(config, clock1), :i_max)) */
double bitcast_src37;
bitcast_src37 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast38;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast38, &bitcast_src37, sizeof(bitcast38));
double bitcast_src39;
bitcast_src39 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast40;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast40, &bitcast_src39, sizeof(bitcast40));
double bitcast_src41;
bitcast_src41 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast42;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast42, &bitcast_src41, sizeof(bitcast42));
double bitcast_src43;
bitcast_src43 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast44;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast44, &bitcast_src43, sizeof(bitcast44));
double bitcast_src45;
bitcast_src45 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast46;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast46, &bitcast_src45, sizeof(bitcast46));
double bitcast_src47;
bitcast_src47 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast48;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast48, &bitcast_src47, sizeof(bitcast48));
double bitcast_src49;
double bitcast_src50;
bitcast_src50 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast51;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast51, &bitcast_src50, sizeof(bitcast51));
bitcast_src49 = ((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast51) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))));
uint64_t bitcast52;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast52, &bitcast_src49, sizeof(bitcast52));
double bitcast_src53;
bitcast_src53 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast54;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast54, &bitcast_src53, sizeof(bitcast54));
weakening_i_q_lim_u28_t_u29 = ((((((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast38) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))))) != (((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast40) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))))))) ? (((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast42) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))))) : (((((config->i_max) != (config->i_max))) ? (config->i_max) : (((((((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast44) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))))) < (config->i_max))) ? (((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast46) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))))) : (((((config->i_max) < (((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast48) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))))))) ? (config->i_max) : (((((((bitcast52) & (9223372036854775808ULL))) != (0ULL))) ? (((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast54) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))))) : (config->i_max))))))))));

/* equation weakening₊i_d_circle(t) = min(*(^(/(getfield(when(config, clock1), :i_max), weakening₊c_max(t)), 2), +(*(weakening₊cc(t), weakening₊ca(t)), *(-1, sqrt(+(*(-1, ^(weakening₊cc(t), 2)), ^(weakening₊c_max(t), 2))), if <(weakening₊i_q_lim(t), 0) then -1 else 1, weakening₊cb(t)))), 0) */
double bitcast_src55;
bitcast_src55 = ((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))));
uint64_t bitcast56;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast56, &bitcast_src55, sizeof(bitcast56));
weakening_i_d_circle_u28_t_u29 = ((((((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))))) != (((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))))))) ? (((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))))) : (((((0.0) != (0.0))) ? (0.0) : (((((((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))))) < (0.0))) ? (((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))))) : (((((0.0) < (((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))))))) ? (0.0) : (((((((bitcast56) & (9223372036854775808ULL))) != (0ULL))) ? (((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))))) : (0.0))))))))));

/* equation weakening₊qc(t) = +(*(-1, ^(weakening₊v_plan(t), 2)), ^(+(*(getfield(when(config, clock1), :psi_m), weakening₊w_e(t)), *(getfield(when(config, clock1), :Rs), weakening₊i_q_lim(t))), 2), *(^(getfield(when(config, clock1), :Ls), 2), ^(weakening₊i_q_lim(t), 2), ^(weakening₊w_e(t), 2))) */
weakening_qc_u28_t_u29 = ((((((-1.0) * (caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(((((config->psi_m) * (weakening_w_e_u28_t_u29))) + (((config->Rs) * (weakening_i_q_lim_u28_t_u29)))), 2LL)))) + (((((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(weakening_i_q_lim_u28_t_u29, 2LL)))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))));

/* equation weakening₊disc(t) = +(*(-1, weakening₊qa(t), weakening₊qc(t)), ^(weakening₊qb(t), 2)) */
weakening_disc_u28_t_u29 = ((((((-1.0) * (weakening_qa_u28_t_u29))) * (weakening_qc_u28_t_u29))) + (caret_f64_i64_f1365eec(weakening_qb_u28_t_u29, 2LL)));

/* equation weakening₊i_d_fw(t) = min(/(+(*(-1, weakening₊qb(t)), sqrt(max(weakening₊disc(t), 0))), weakening₊qa(t)), 0) */
double bitcast_src57;
bitcast_src57 = weakening_disc_u28_t_u29;
uint64_t bitcast58;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast58, &bitcast_src57, sizeof(bitcast58));
double bitcast_src59;
bitcast_src59 = weakening_disc_u28_t_u29;
uint64_t bitcast60;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast60, &bitcast_src59, sizeof(bitcast60));
double bitcast_src61;
bitcast_src61 = weakening_disc_u28_t_u29;
uint64_t bitcast62;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast62, &bitcast_src61, sizeof(bitcast62));
double bitcast_src63;
bitcast_src63 = weakening_disc_u28_t_u29;
uint64_t bitcast64;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast64, &bitcast_src63, sizeof(bitcast64));
double bitcast_src65;
bitcast_src65 = weakening_disc_u28_t_u29;
uint64_t bitcast66;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast66, &bitcast_src65, sizeof(bitcast66));
double bitcast_src67;
bitcast_src67 = weakening_disc_u28_t_u29;
uint64_t bitcast68;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast68, &bitcast_src67, sizeof(bitcast68));
double bitcast_src69;
double bitcast_src70;
bitcast_src70 = weakening_disc_u28_t_u29;
uint64_t bitcast71;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast71, &bitcast_src70, sizeof(bitcast71));
bitcast_src69 = ((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast71) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29));
uint64_t bitcast72;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast72, &bitcast_src69, sizeof(bitcast72));
double bitcast_src73;
bitcast_src73 = weakening_disc_u28_t_u29;
uint64_t bitcast74;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast74, &bitcast_src73, sizeof(bitcast74));
weakening_i_d_fw_u28_t_u29 = ((((((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast58) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29))) != (((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast60) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29))))) ? (((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast62) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29))) : (((((0.0) != (0.0))) ? (0.0) : (((((((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast64) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29))) < (0.0))) ? (((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast66) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29))) : (((((0.0) < (((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast68) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29))))) ? (0.0) : (((((((bitcast72) & (9223372036854775808ULL))) != (0ULL))) ? (((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast74) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29))) : (0.0))))))))));

/* equation weakening₊i_d_ref(t) = if getfield(when(config, clock1), :field_weakening) then if <(weakening₊disc(t), 0) then weakening₊i_d_circle(t) else if <(^(getfield(when(config, clock1), :i_max), 2), +(^(weakening₊i_q_lim(t), 2), ^(weakening₊i_d_fw(t), 2))) then weakening₊i_d_circle(t) else weakening₊i_d_fw(t) else 0.0 */
if (config->field_weakening) {
if (((((weakening_disc_u28_t_u29) < (0.0))) | (false))) {
weakening_i_d_ref_u28_t_u29 = weakening_i_d_circle_u28_t_u29;
} else {
if (((caret_f64_i64_f1365eec(config->i_max, 2LL)) < (((caret_f64_i64_f1365eec(weakening_i_q_lim_u28_t_u29, 2LL)) + (caret_f64_i64_f1365eec(weakening_i_d_fw_u28_t_u29, 2LL)))))) {
weakening_i_d_ref_u28_t_u29 = weakening_i_d_circle_u28_t_u29;
} else {
weakening_i_d_ref_u28_t_u29 = weakening_i_d_fw_u28_t_u29;
}
}
} else {
weakening_i_d_ref_u28_t_u29 = 0.0;
}

/* equation i_d_ref = weakening₊i_d_ref(t) */
i_d_ref = weakening_i_d_ref_u28_t_u29;

/* equation weakening₊i_q_ref(t) = min(max(weakening₊i_q_lim(t), *(-1, sqrt(+(*(-1, ^(weakening₊i_d_ref(t), 2)), ^(getfield(when(config, clock1), :i_max), 2))))), sqrt(+(*(-1, ^(weakening₊i_d_ref(t), 2)), ^(getfield(when(config, clock1), :i_max), 2)))) */
double bitcast_src75;
bitcast_src75 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast76;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast76, &bitcast_src75, sizeof(bitcast76));
double bitcast_src77;
bitcast_src77 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast78;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast78, &bitcast_src77, sizeof(bitcast78));
double bitcast_src79;
bitcast_src79 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast80;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast80, &bitcast_src79, sizeof(bitcast80));
double bitcast_src81;
bitcast_src81 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast82;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast82, &bitcast_src81, sizeof(bitcast82));
double bitcast_src83;
bitcast_src83 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast84;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast84, &bitcast_src83, sizeof(bitcast84));
double bitcast_src85;
bitcast_src85 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast86;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast86, &bitcast_src85, sizeof(bitcast86));
double bitcast_src87;
double bitcast_src88;
bitcast_src88 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast89;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast89, &bitcast_src88, sizeof(bitcast89));
bitcast_src87 = ((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast89) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))));
uint64_t bitcast90;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast90, &bitcast_src87, sizeof(bitcast90));
double bitcast_src91;
bitcast_src91 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast92;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast92, &bitcast_src91, sizeof(bitcast92));
weakening_i_q_ref_u28_t_u29 = ((((((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast76) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))))) != (((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast78) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))))))) ? (((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast80) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))))) : (((((sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))) != (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) ? (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))) : (((((((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast82) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))))) < (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) ? (((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast84) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))))) : (((((sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))) < (((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast86) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))))))) ? (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))) : (((((((bitcast90) & (9223372036854775808ULL))) != (0ULL))) ? (((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast92) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))))) : (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))))))));

/* equation i_q_ref = weakening₊i_q_ref(t) */
i_q_ref = weakening_i_q_ref_u28_t_u29;

/* equation speed_pi₊I(t)@3 = pre(speed_pi₊I(t)) */
self->speed_pi_I_u28_t_u29 = speed_pi_I_u28_t_u29;

/* equation first_tick@5 = pre(false; init=true) */
self->first_tick_5 = false;

/* equation speed_pi₊eI(t)@4 = pre(speed_pi₊eI(t)) */
self->speed_pi_eI_u28_t_u29 = speed_pi_eI_u28_t_u29;

/* equation first_tick@6 = pre(false; init=true) */
self->first_tick_6 = false;
}
actuator_controller_out result;
result.i_d_ref = i_d_ref;
result.i_q_ref = i_q_ref;
result.has_i_d_ref = clock1;
result.has_i_q_ref = clock1;
return result;
}
// cppcheck-suppress-end misra-c2012-8.7
/* C interface for @node top(x_ref::Float64, v_ref::Float64, x::Float64, w::Float64, v_dc::Float64, clock1::Bool, config::SynchToolkit.SynchRuntime.Config) */
// cppcheck-suppress-begin misra-c2012-8.7 ; exported entry point
void actuator_controller_step_c(double x_ref, double v_ref, double x, double w, double v_dc, bool clock1, Config * config, double * i_d_ref, bool * has_i_d_ref, double * i_q_ref, bool * has_i_q_ref, actuator_controller_mem * self) {
actuator_controller_out result;
result = actuator_controller_step(x_ref, v_ref, x, w, v_dc, clock1, config, self);
*has_i_d_ref = result.has_i_d_ref;
if (*has_i_d_ref) {
*i_d_ref = result.i_d_ref;
}
*has_i_q_ref = result.has_i_q_ref;
if (*has_i_q_ref) {
*i_q_ref = result.i_q_ref;
}
}
// cppcheck-suppress-end misra-c2012-8.7

/* reset for @node top at SynchToolkit/FUnNU/src/runtime_compiled.jl:76 */
// cppcheck-suppress-begin misra-c2012-8.7 ; exported entry point
void actuator_controller_reset(actuator_controller_mem* self) {
/* equation first_tick@5 = pre(false; init=true) */
self->first_tick_5 = true;

/* equation first_tick@6 = pre(false; init=true) */
self->first_tick_6 = true;
}
// cppcheck-suppress-end misra-c2012-8.7

const size_t actuator_controller_state_size = sizeof(actuator_controller_mem);
