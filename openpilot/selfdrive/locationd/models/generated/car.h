#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_9180132032645147949);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_9029416972366639567);
void car_H_mod_fun(double *state, double *out_5720005763327542572);
void car_f_fun(double *state, double dt, double *out_2409166504265979832);
void car_F_fun(double *state, double dt, double *out_7968811254900387004);
void car_h_25(double *state, double *unused, double *out_9142930009688978774);
void car_H_25(double *state, double *unused, double *out_3473182462584694665);
void car_h_24(double *state, double *unused, double *out_4954064138421611203);
void car_H_24(double *state, double *unused, double *out_8219691789551203699);
void car_h_30(double *state, double *unused, double *out_4297688729575588385);
void car_H_30(double *state, double *unused, double *out_954849504077446038);
void car_h_26(double *state, double *unused, double *out_4498620734690408755);
void car_H_26(double *state, double *unused, double *out_7214685781458750889);
void car_h_27(double *state, double *unused, double *out_5085600116619797568);
void car_H_27(double *state, double *unused, double *out_1268744567106497179);
void car_h_29(double *state, double *unused, double *out_3354178876673925950);
void car_H_29(double *state, double *unused, double *out_444618159763053854);
void car_h_28(double *state, double *unused, double *out_7718414086008797213);
void car_H_28(double *state, double *unused, double *out_5527017176832584428);
void car_h_31(double *state, double *unused, double *out_7847192105779624364);
void car_H_31(double *state, double *unused, double *out_7840893883692102365);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}