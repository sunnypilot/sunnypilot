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
void car_err_fun(double *nom_x, double *delta_x, double *out_6086342599727376519);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8934686007067315247);
void car_H_mod_fun(double *state, double *out_9035730523416305373);
void car_f_fun(double *state, double dt, double *out_884568293573803875);
void car_F_fun(double *state, double dt, double *out_1877906599021273150);
void car_h_25(double *state, double *unused, double *out_251167457987996475);
void car_H_25(double *state, double *unused, double *out_1114392490442445568);
void car_h_24(double *state, double *unused, double *out_8127165888818111207);
void car_H_24(double *state, double *unused, double *out_4528684002585500028);
void car_h_30(double *state, double *unused, double *out_8144106952872519834);
void car_H_30(double *state, double *unused, double *out_5642088820570053766);
void car_h_26(double *state, double *unused, double *out_5331554849602666451);
void car_H_26(double *state, double *unused, double *out_4855895809316501792);
void car_h_27(double *state, double *unused, double *out_4750505809672849170);
void car_H_27(double *state, double *unused, double *out_7816852132370478677);
void car_h_29(double *state, double *unused, double *out_3299874417043966003);
void car_H_29(double *state, double *unused, double *out_5131857476255661582);
void car_h_28(double *state, double *unused, double *out_4231463362333991595);
void car_H_28(double *state, double *unused, double *out_3168227204690335331);
void car_h_31(double *state, double *unused, double *out_526361520272502364);
void car_H_31(double *state, double *unused, double *out_5482103911549853268);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}