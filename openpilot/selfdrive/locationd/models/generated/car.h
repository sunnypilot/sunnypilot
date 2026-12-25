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
void car_err_fun(double *nom_x, double *delta_x, double *out_4670197196690190684);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6926925458705629275);
void car_H_mod_fun(double *state, double *out_8624910601652315426);
void car_f_fun(double *state, double dt, double *out_7187170936995400167);
void car_F_fun(double *state, double dt, double *out_4626134159231302418);
void car_h_25(double *state, double *unused, double *out_8531595165030915007);
void car_H_25(double *state, double *unused, double *out_2528002235045940810);
void car_h_24(double *state, double *unused, double *out_2868619886261146685);
void car_H_24(double *state, double *unused, double *out_6085927833848263946);
void car_h_30(double *state, double *unused, double *out_6277699380424614259);
void car_H_30(double *state, double *unused, double *out_5046335193553189437);
void car_h_26(double *state, double *unused, double *out_3240913328980281574);
void car_H_26(double *state, double *unused, double *out_1213501083828115414);
void car_h_27(double *state, double *unused, double *out_7588085312129252572);
void car_H_27(double *state, double *unused, double *out_2871571881752764526);
void car_h_29(double *state, double *unused, double *out_1276026112763768614);
void car_H_29(double *state, double *unused, double *out_5556566537867581621);
void car_h_28(double *state, double *unused, double *out_152941877700551759);
void car_H_28(double *state, double *unused, double *out_474167520798051047);
void car_h_31(double *state, double *unused, double *out_8256401102746409118);
void car_H_31(double *state, double *unused, double *out_1839709186061466890);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}