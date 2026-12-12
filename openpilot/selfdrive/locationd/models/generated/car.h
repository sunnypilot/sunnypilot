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
void car_err_fun(double *nom_x, double *delta_x, double *out_1651670066070672123);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4547965792339865895);
void car_H_mod_fun(double *state, double *out_7509312385313271777);
void car_f_fun(double *state, double dt, double *out_2723723615884406627);
void car_F_fun(double *state, double dt, double *out_6090548633467155935);
void car_h_25(double *state, double *unused, double *out_3573837409737030021);
void car_H_25(double *state, double *unused, double *out_1744243462484042602);
void car_h_24(double *state, double *unused, double *out_4553254335983247032);
void car_H_24(double *state, double *unused, double *out_8398448920592228359);
void car_h_30(double *state, double *unused, double *out_4307435241017019164);
void car_H_30(double *state, double *unused, double *out_2783452867643565596);
void car_h_26(double *state, double *unused, double *out_694238026643826481);
void car_H_26(double *state, double *unused, double *out_1997259856390013622);
void car_h_27(double *state, double *unused, double *out_3218405563894701758);
void car_H_27(double *state, double *unused, double *out_4958216179443990507);
void car_h_29(double *state, double *unused, double *out_7712957291828326671);
void car_H_29(double *state, double *unused, double *out_2273221523329173412);
void car_h_28(double *state, double *unused, double *out_8220078831555547403);
void car_H_28(double *state, double *unused, double *out_7355620540398703986);
void car_h_31(double *state, double *unused, double *out_1271403870376360368);
void car_H_31(double *state, double *unused, double *out_2623467958623365098);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}