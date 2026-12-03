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
void car_err_fun(double *nom_x, double *delta_x, double *out_6260459462328839733);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7798149954911460365);
void car_H_mod_fun(double *state, double *out_2232983710753508558);
void car_f_fun(double *state, double dt, double *out_6450959350259956477);
void car_F_fun(double *state, double dt, double *out_2815838042347539124);
void car_h_25(double *state, double *unused, double *out_5943934556576628922);
void car_H_25(double *state, double *unused, double *out_1290064927891856590);
void car_h_24(double *state, double *unused, double *out_5090867961922235686);
void car_H_24(double *state, double *unused, double *out_2267860670910466546);
void car_h_30(double *state, double *unused, double *out_4818016804709555067);
void car_H_30(double *state, double *unused, double *out_5626625413599760165);
void car_h_26(double *state, double *unused, double *out_183656462951290578);
void car_H_26(double *state, double *unused, double *out_5031568246765912814);
void car_h_27(double *state, double *unused, double *out_2852374907689368218);
void car_H_27(double *state, double *unused, double *out_3451862101799335254);
void car_h_29(double *state, double *unused, double *out_667067226631277388);
void car_H_29(double *state, double *unused, double *out_1738499374929784221);
void car_h_28(double *state, double *unused, double *out_7198086010874830531);
void car_H_28(double *state, double *unused, double *out_3343899642139746353);
void car_h_31(double *state, double *unused, double *out_6010981836399979079);
void car_H_31(double *state, double *unused, double *out_1259418966014896162);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}