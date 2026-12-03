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
void car_err_fun(double *nom_x, double *delta_x, double *out_6026569597240000968);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5832300711159177108);
void car_H_mod_fun(double *state, double *out_2323102714426253726);
void car_f_fun(double *state, double dt, double *out_2147009431094175261);
void car_F_fun(double *state, double dt, double *out_4545076970698607675);
void car_h_25(double *state, double *unused, double *out_4023203243253698317);
void car_H_25(double *state, double *unused, double *out_3272223636454735935);
void car_h_24(double *state, double *unused, double *out_2436480039536073458);
void car_H_24(double *state, double *unused, double *out_6830149235257059071);
void car_h_30(double *state, double *unused, double *out_6542268179701804114);
void car_H_30(double *state, double *unused, double *out_3142884689311495865);
void car_h_26(double *state, double *unused, double *out_5598758326800141679);
void car_H_26(double *state, double *unused, double *out_469279682419320289);
void car_h_27(double *state, double *unused, double *out_9024876510914543962);
void car_H_27(double *state, double *unused, double *out_968121377511070954);
void car_h_29(double *state, double *unused, double *out_9146673500510501765);
void car_H_29(double *state, double *unused, double *out_745241349358480079);
void car_h_28(double *state, double *unused, double *out_8818551678118530137);
void car_H_28(double *state, double *unused, double *out_1218388922206846172);
void car_h_31(double *state, double *unused, double *out_385753714999675967);
void car_H_31(double *state, double *unused, double *out_3302869598331696363);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}