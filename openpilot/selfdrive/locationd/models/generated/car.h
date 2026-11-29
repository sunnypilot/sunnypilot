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
void car_err_fun(double *nom_x, double *delta_x, double *out_8240421491563361240);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6914926822647590994);
void car_H_mod_fun(double *state, double *out_561762666341114704);
void car_f_fun(double *state, double dt, double *out_501741451878738685);
void car_F_fun(double *state, double dt, double *out_9118730550037776269);
void car_h_25(double *state, double *unused, double *out_7122489490265823164);
void car_H_25(double *state, double *unused, double *out_6821752007178854201);
void car_h_24(double *state, double *unused, double *out_8226117433674441840);
void car_H_24(double *state, double *unused, double *out_7642668915132929517);
void car_h_30(double *state, double *unused, double *out_4960660605141912591);
void car_H_30(double *state, double *unused, double *out_94938334312762554);
void car_h_26(double *state, double *unused, double *out_2356255284333214940);
void car_H_26(double *state, double *unused, double *out_3517226037418053600);
void car_h_27(double *state, double *unused, double *out_1556388306205313299);
void car_H_27(double *state, double *unused, double *out_2079824977487662357);
void car_h_29(double *state, double *unused, double *out_4504114296560798260);
void car_H_29(double *state, double *unused, double *out_605169678627154738);
void car_h_28(double *state, double *unused, double *out_4842653211208535847);
void car_H_28(double *state, double *unused, double *out_4477229338442375836);
void car_h_31(double *state, double *unused, double *out_2684377106725186568);
void car_H_31(double *state, double *unused, double *out_254923243332963052);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}